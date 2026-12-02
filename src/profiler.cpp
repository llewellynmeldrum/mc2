#include "engine/engine_profiler.hpp"
#include "util/cppslop.hpp"
#include "core/logger.hpp"
#include "meta/stable_type_name.hpp"

Profiler::Profiler(){
    LOG_THIS_CTOR();
}
Profiler::~Profiler(){
    LOG_THIS_DTOR();
}
