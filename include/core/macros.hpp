#pragma once 

#define THIS_TYPE std::remove_pointer_t<decltype(this)>

// SUBSECTION: keyword reassignments and language stuff
// delete is so easy to miss, and I often read it as 'default'. This helps distinguish them
#define DELETE delete

// Im lazy
#define cast static_cast

// I dont like how messy these are, so for classes with really simple semantics,
// (eg. this class should not be movable or copyable), i find these macros
// read a lot nicer. Less clutter, especially when they are placed at the top of 
// the class (as they should be, value semantics bugs are cancer)
#define NO_COPY_CTOR(T )    T(const T &) = DELETE;
#define NO_COPY_ASSN(T )    T& operator=(const T &) = DELETE;
#define NO_MOVE_CTOR(T )    T(T &&) = DELETE;
#define NO_MOVE_ASSN(T )    T& operator=(T &&) = DELETE;

#define COPY_CTOR(T, ...)    T(const T __VA_ARGS__ &)
#define COPY_ASSN(T, ...)    T& operator=(const T __VA_ARGS__ &)
#define MOVE_CTOR(T, ...)    T(T __VA_ARGS__ &&)
#define MOVE_ASSN(T, ...)    T& operator=(T __VA_ARGS__ &&)

#define DEFAULT_CTOR(T, ...)    T()
#define DEFAULT_DTOR(T, ...)    ~T()


// I dont know why this (or something similar) isnt a builtin keyword.
// Forward declarations like 'struct foo;' are so easy to miss, and imo 
// they should always be very intentional. You should be forced to stop and think:
//  "why am i forward declaring this? Is this the right idea? Am I micro-optimizing compile times
//  on a 2000 line project? Am I overusing PIMPL because our lord and saviour scott meyers told 
//  me it would solve all of my problems?"
#define FORWARD_DECLARE_STRUCT(NAME) struct NAME;
#define FORWARD_DECLARE_CLASS(NAME) class NAME;

#define FORWARD_DECLARE_NS_STRUCT(NS, NAME) namespace NS{ struct NAME; };
#define FORWARD_DECLARE_NS_CLASS(NS, NAME) namespace NS{ class NAME; };

// SUBSECTION: Preprocessor helpers
#define NOP ((void)0)
#define CONCAT(a,b) a##b
