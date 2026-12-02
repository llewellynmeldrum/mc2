# Readme for the includes

## Subdirectories
### `core`
Contains interdependent, project specific files. Header files here are free to depend on eachother, or project specific libraries, etc.

### `util`
Contains PROJECT AGNOSTIC helper headers, like generic data structures, std library wrappers, etc. These should either be only allowed to depend on the STL, or maybe they could also depend on libraries which i almost always use, like libassert, cpptrace, etc.

### `shared`
This directory contains includes that can be included in slang shader files, AND regular cpphpp files. It is the only folder in the `-I` for `gcc` and `slangc`

### `vk`
Vulkan specific stuff. Should be decently renderer agnostic, this is for vulkan wrappers, extensions, etc.

### `shaders`
This directory contains includes that can ONLY be included by slang shader source code. 


### `engine`, `input`, `platform`, `r2d`, `r3d`, `ui`
Subsystem includes. Should be relatively separated from eachother, but can depend on any other stuff, like core, shared, or vk.
