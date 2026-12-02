#include "world/world.hpp"
#include "util/cppslop.hpp"
#include "core/logger.hpp"
#include "meta/stable_type_name.hpp"

World::World(){
    LOG_THIS_CTOR();
}
World::~World(){
    LOG_THIS_DTOR();
}
