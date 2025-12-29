#ifndef THRUST_WARNING_H
#define THRUST_WARNING_H

#ifdef _MSC_VER
#define THRUST_MSVC_WARNINGS_PUSH \
    __pragma(warning(push))         \
    __pragma(warning(disable : 4996))

#define THRUST_MSVC_WARNINGS_POP \
    __pragma(warning(pop))
#else
#define THRUST_MSVC_WARNINGS_PUSH
#define THRUST_MSVC_WARNINGS_POP
#endif

#endif // THRUST_WARNING_H
