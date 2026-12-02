# TODO:


Make the split between the active renderer state, the gpu device, and the 'presenter'


Fix rename_header bug:
- Currently, if a target header to be renamed (such as include/debug.hpp) is found WITHIN a larger include, 
(such as include/vk/debug.hpp), the file 'include/vk/debug.hpp' gets the rename. This is not correct and is annoying
