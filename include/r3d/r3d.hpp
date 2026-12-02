#pragma once
#ifndef __cplusplus
#error "This header is intended for c++ only."
#endif // __cplusplus
#include <unordered_map>

#include <stb_image_write.hpp>
#include <stb_rect_pack.hpp>
#include <stb_truetype.hpp>

#include "types/byte_span.hpp"
#include "vk/vk_push_constants.hpp"
#include "core/transformations.hpp"

#include "vk/vk_image_helpers.hpp"
#include "vk/vma_raii.hpp"
#include "r3d/r3d_buffer_helpers.hpp"
#include "r3d/r3d_types.hpp"

FORWARD_DECLARE_STRUCT(SDL_Window);
FORWARD_DECLARE_STRUCT(SDL_KeyboardEvent);

struct GpuContext{
    u32                                  queueFamily{};
    vk::raii::Context                    context{};
    vk::raii::Instance                   instance                {nullptr};
    vk::raii::DebugUtilsMessengerEXT     debugMessenger          {nullptr};
    vk::raii::SurfaceKHR                 surface                 {nullptr};

    vk::raii::PhysicalDevice             physicalDevice          {nullptr};
    vk::raii::Device                     device                  {nullptr};
    vk::raii::Queue                      queue                   {nullptr};

    Swapchain                            swapchain{};

    vk::raii::DescriptorPool             descriptorPool         {nullptr};
    vk::raii::DescriptorSetLayout        descriptorSetLayout    {nullptr};
    std::vector<vk::raii::DescriptorSet> descriptorSets;                // indexed by frame
    
    RaiiVmaAllocator        m_allocator{nullptr};
    // blocks thread until the gpu is idle 
    auto await_idle() const -> void{
        device.waitIdle();
    }
};
struct RenderContext{ 
    SDL_Window*                          window{};
    glm::vec2                            windowLogicalExtent;
    glm::vec2                            windowPixelExtent;
    std::vector<FrameData>               inflightFrames{};
    u32                                  frameCount{0};
    glm::vec2                            viewportOffset {0.0f,0.0f};
    bool                                 requiresSwapchainRecreation{};
};

struct Renderer3D {
  public:
    Renderer3D(SDL_Window* window, glm::vec2 window_extent, f32 pixel_density);
    ~Renderer3D();
    
    static constexpr auto                k_shader_spirv_path = "shaders/bin/main_shaders.spv"sv;
    static constexpr u32                 k_syncFrameCount = 2;
    static constexpr u32                 k_apiVersion = vk::ApiVersion13;
    static constexpr bool                k_useValidationLayers{true};



    GpuContext              m_gpuContext;
    RenderContext           m_rendContext;



    DepthAttachment                      m_depthImage{nullptr};

    vk::PolygonMode                      m_vkPolygonMode {vk::PolygonMode::eFill};
    static constexpr inline auto vk_enabledDynamicState = std::array{
        vk::DynamicState::eViewport, 
        vk::DynamicState::eScissor,
        vk::DynamicState::ePolygonModeEXT,
    };

    Pipeline<PushConstants::ModelMatrix>                m_fill_pipeline{};
    Pipeline<PushConstants::ModelMatrix>                m_line_pipeline{};
    Pipeline<PushConstants::Transform2D>                m_voxel_dda_pipeline{};

    using ShaderModuleWrapper = detail::helpers::ShaderModuleWrapper;
    auto init_fill_pipeline     (ShaderModuleWrapper const& shader) -> void;
    auto init_line_pipeline     (ShaderModuleWrapper const& shader) -> void;
    auto init_2d_pipeline       (ShaderModuleWrapper const& shader) -> void;


    auto get_framebuffer_size() const noexcept -> vk::Extent2D;

    auto toggle_wireframe() -> void;


    auto prepare_render_attachments(
        vk::raii::CommandBuffer const& cmdBuf,
        u32 imageIndex, 
        std::array<f32, 4> clearColor
    ) -> RenderAttachmentContext;



    auto record_commands(
        Camera const& cam,
        FrameData const& frame, u32 imageIndex
    ) -> void;

    auto set_dynamic_state(vk::raii::CommandBuffer const& cmdBuf) 
    -> void;


    auto get_current_frame(this auto& self) -> FrameData&{
        return self.m_rendContext.inflightFrames.at(self.get_current_frame_index());
    }

    [[nodiscard]]
    auto get_current_frame_index() 
    const -> u32;

    auto is_initialized() -> bool;

    auto init(
        SDL_Window* window,
        glm::uvec2 window_extent
    ) -> void;

    auto cleanup() -> void;
    auto cleanup_imgui() -> void;

    auto draw( Camera const& cam) -> void;

    auto present_image(
        u32 imageIndex,
        vk::Result acquire_res
    ) -> void;

    

    auto update_window_extent(glm::vec2 new_logical_extent) -> void;
        
    auto copy_buffer(
        vk::Buffer const & src,
        vk::Buffer const& dst,
        vk::DeviceSize size,
        vk::DeviceSize offset=0
    ) -> void;
  private:

    auto recreate_swapchain() -> void;

    auto init_vulkan() -> void;
    auto record_imgui_commands(vk::raii::CommandBuffer const& cmdBuf) -> void;



    // invokes record_fn(cmdBuf) on a temporary command buf, created and destroyed automatically.

    auto init_sync_structures() -> void;

    auto upload_mesh_data(
        std::span<const GpuMesh3D::VertexType> in_vertices,
        std::span<const GpuMesh3D::IndexType> in_indices
    ) -> void;

    // drawing shit
    auto update_ubo(
        FrameData const& frame,
        Camera const& cam
    ) -> void;


    auto begin_single_use_cmd() -> vk::raii::CommandBuffer;

    auto end_single_use_cmd(vk::raii::CommandBuffer&& cmdBuf) 
    const -> void;

    auto get_viewport() const
    -> vk::Viewport;

    auto get_scissor() const
    -> vk::Rect2D;

    static constexpr f32 k_depthMin {0.0f};
    static constexpr f32 k_depthMax {1.0f};
    static constexpr f32 k_depthFar {0.0f};
    static constexpr f32 k_depthNear{1.0f};
    f32 m_pixelDensity;
    auto make_texture_2d(
        ImageData const& img_data,
        vk::ImageLayout layout = vk::ImageLayout::eShaderReadOnlyOptimal
    ) -> Texture2D{
        auto res = Texture2D{};
        res.layout = layout;
        res.textureImage = upload_texture_image(img_data);
        res.image_view = Texture2D::make_view(res.textureImage, img_data.meta.vk_format, m_gpuContext.device);
        res.sampler = Texture2D::make_sampler(m_gpuContext.device,m_gpuContext.physicalDevice);
        res.descriptor_image_info = Texture2D::make_descriptor_image_info(res.sampler,res.image_view, res.layout);
        return res;
    }

    auto make_texture_2d(
        std::string_view file_name,
        vk::ImageLayout layout = vk::ImageLayout::eShaderReadOnlyOptimal
    ) -> Texture2D{
        return make_texture_2d(
            ImageData::from_filename(file_name),
            layout
        );
    }

    auto upload_texture_image(
        ImageData const& img_raw_data
    )-> AllocatedImage {
        LOG_DBG("[{}] - uploadImage  :  BEGIN.",img_raw_data.meta.file_name);
        ASSERT(img_raw_data.buf.size() > 0, "Vulkan does not support buffers of 0 bytes without extensions");
        auto stagingBuffer = AllocatedBuffer(m_gpuContext.m_allocator,
            vk::BufferCreateInfo{}
                .setSize(img_raw_data.image_size_bytes())
                .setUsage(vk::BufferUsageFlagBits::eTransferSrc)
                .setSharingMode(vk::SharingMode::eExclusive)
            ,
            VmaAllocationCreateInfo{
                .flags = VMA_ALLOCATION_CREATE_MAPPED_BIT | VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT,
                .usage = VMA_MEMORY_USAGE_AUTO
            },
            "Texture image Staging buf"
        );
        LOG_DBG("[{}] - uploadImage  :  Allocated staging buffer ({})",img_raw_data.meta.file_name,img_raw_data.buf.size());
        ASSERT(stagingBuffer.mapped_ptr != nullptr);
        // 2. Copy the data into the staging buffer

        auto image_cpu_to_staging_res = VkResult{};
        LOG_DBG("image raw data size: {}",img_raw_data.image_size_bytes());
        image_cpu_to_staging_res = vmaCopyMemoryToAllocation(
            m_gpuContext.m_allocator,
            img_raw_data.buf.data(),
            stagingBuffer.allocation,
            0,
            vk::DeviceSize{img_raw_data.image_size_bytes()}
        );
        if (image_cpu_to_staging_res != VkResult::VK_SUCCESS){
            LOG_FATAL("Failed to copy cpu image data into staging buffer.");
        }
        LOG_DBG("uploadImage :  Uploaded image data to staging buffer");

        // 2. create the texture image
        auto textureImage = AllocatedImage(m_gpuContext.m_allocator,
            vk::ImageCreateInfo{}
                .setImageType(vk::ImageType::e2D)
                .setFormat(img_raw_data.meta.vk_format)
                .setExtent({static_cast<u32>(img_raw_data.meta.px_w),static_cast<u32>(img_raw_data.meta.px_h),1})
                .setMipLevels(1)
                .setArrayLayers(1)
                .setSamples(vk::SampleCountFlagBits::e1)
                .setTiling(vk::ImageTiling::eOptimal)
                .setUsage(vk::ImageUsageFlagBits::eTransferDst | vk::ImageUsageFlagBits::eSampled)
                .setSharingMode(vk::SharingMode::eExclusive)
            ,
            VmaAllocationCreateInfo{
                .usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE
            },
            "Texture image buffer"
        );
        LOG_DBG("Texture2D.uploadImage :  Created allocated image");

        auto cmd = begin_single_use_cmd();
        transition_img_layout(
            cmd,
            textureImage.image, 
            vk::ImageLayout::eUndefined, vk::ImageLayout::eTransferDstOptimal,
            vk::ImageAspectFlagBits::eColor
        );
        copy_buffer_to_image(cmd,stagingBuffer.buffer, textureImage.image, img_raw_data.get_extent2d());
        transition_img_layout(
            cmd,
            textureImage.image, 
            vk::ImageLayout::eTransferDstOptimal, vk::ImageLayout::eShaderReadOnlyOptimal,
            vk::ImageAspectFlagBits::eColor
        );
        end_single_use_cmd(std::move(cmd));
        LOG_DBG("uploadImage :  Copied staging buffer data to allocated image.");
        return textureImage;
    }


    glm::vec2 logical_to_pixel(glm::vec2 pLogical) const{ return detail::logical_to_pixel(pLogical,m_pixelDensity);}
    glm::vec2 pixel_to_logical(glm::vec2 pPixel) const{ return detail::pixel_to_logical(pPixel,m_pixelDensity);}
};

