#pragma once 
template<typename T> requires std::integral<T> && (!std::same_as<T,bool>)
auto euclid_mod(T a, T b){
    int r = a %b;
    return T{r<0 ? r+std::abs(b) : r};
}
