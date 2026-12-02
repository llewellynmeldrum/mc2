#pragma once
#ifndef __cplusplus
	#error "This header is intended for c++ only."
#endif // __cplusplus
#include <glm/ext/vector_float2.hpp>
#include <glm/ext/vector_float3.hpp>

#include "types/primitives.hpp"
namespace detail{

inline constexpr auto logical_to_pixel(glm::vec2 pLogical, f32 pixel_extent){
    return glm::vec2{
        pLogical.x * pixel_extent,
        pLogical.y * pixel_extent,
    };
}
inline constexpr auto pixel_to_logical(glm::vec2 pPixel, f32 pixel_extent){
    return glm::vec2{
        pPixel.x / pixel_extent,
        pPixel.y / pixel_extent,
    };
}
}// NAMESPACE: detail
