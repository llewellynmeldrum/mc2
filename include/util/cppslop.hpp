#pragma once

#include <cmath>
#include <stack>
#include <deque>
#include <ranges>

#include "meta/meta_common.hpp"
#include "types/primitives.hpp"


// The ctor that never was
template<typename T, typename Container=std::deque<T>>
constexpr inline auto init_stack(std::initializer_list<T> in){
    return std::stack<T,Container>(std::from_range, in);
}




// Helper for std::visit stuff
template<typename... Ts> struct overloaded : Ts... {using Ts::operator()...;};

//NOTE: instantiate this to get a compile error with the type name included
template <typename T>
struct force_type_error;
