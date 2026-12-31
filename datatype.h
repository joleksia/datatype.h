#if defined (__cplusplus)
# pragma once
#endif
#
#if !defined (_datatype_h_)
# define _datatype_h_ 1
#
# /* Define platform macros */
# if defined (__linux__) || \
     defined (__gnu_linux__)
#  define DATATYPE_PLATFORM "linux"
#  define DATATYPE_PLATFORM_LINUX 1
#
# elif defined (__APPLE__) || \
       defined (__MACH__)
#  define DATATYPE_PLATFORM "apple"
#  define DATATYPE_PLATFORM_APPLE 1
#
# elif defined (_WIN16)      || \
       defined (_WIN32)      || \
       defined (_WIN64)      || \
       defined (__MINGW32__) || \
       defined (__MINGW64__) || \
       defined (__CYGWIN__)  || \
       defined (__MSYS__)
#  define DATATYPE_PLATFORM "windows"
#  define DATATYPE_PLATFORM_WINDOWS 1
#
# elif defined (__bsdi__)       || \
       defined (__FreeBSD__)    || \
       defined (__NetBSD__)     || \
       defined (__DragonFly__)  || \
       defined (__MidnightBSD__)
#  define DATATYPE_PLATFORM "bsd"
#  define DATATYPE_PLATFORM_BSD 1
#
# else
#  error /* No valid platform found */
# endif
#
# include "./vector.h"
# include "./queue.h"
#
#endif /* _datatype_h_ */
