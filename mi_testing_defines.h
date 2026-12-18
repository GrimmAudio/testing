#ifndef MI_TESTING_DEFINES_H
#define MI_TESTING_DEFINES_H

#ifndef MI_TEST_RUNS_INIT
#define MI_TEST_RUNS_INIT    16
#endif
#ifndef MI_TEST_SUITES_INIT
#define MI_TEST_SUITES_INIT  16
#endif

#ifndef __cplusplus
#define false      0
#define true       1
#endif

typedef uint8_t     mit_u8;
typedef uint16_t    mit_u16;
typedef uint32_t    mit_u32;
typedef uint64_t    mit_u64;

typedef int8_t      mit_i8;
typedef int16_t     mit_i16;
typedef int32_t     mit_i32;
typedef int64_t     mit_i64;

typedef int32_t     mit_b32;

typedef float       mit_f32;
typedef double      mit_f64;

typedef struct mit_str { mit_i64 len; char *buf; } mit_str;

#define MIT_U32_MAX 0xFFFFFFFF

#define mit_func    static
#define mit_glbl    static

#define mit_unused(x)  ((void)(x))

// NOTE(michiel): Added (x - x) here to force integral promotion to the size of x
#define mit_align_down(x, a)        ((x) & ~(((x) - (x)) + (a) - 1))
#define mit_align_up(x, a)          mit_align_down((x) + (a) - 1, (a))
#define mit_align_ptr_down(p, a)    ((void *)mit_align_down((mit_u64)(p), (a)))
#define mit_align_ptr_up(p, a)      ((void *)mit_align_up((mit_u64)(p), (a)))

#define mit_copy_arr(cnt, src, dst) memcpy(dst, src, cnt * sizeof(src[0]))

#if defined(_MSC_VER) && _MSC_VER
#define MI_COMPILER_MSVC 1
#else
#define MI_COMPILER_MSVC 0
#endif

#ifndef MI_PLATFORM_LINUX
#define MI_PLATFORM_LINUX 0
#endif

#ifndef MI_PLATFORM_WIN32
#define MI_PLATFORM_WIN32 0
#endif

#ifndef MI_PLATFORM_APPLE
#define MI_PLATFORM_APPLE 0
#endif

#ifdef __cplusplus
#define MI_USE_CPLUSPLUS 1
#else
#define MI_USE_CPLUSPLUS 0
#endif

//-
// NOTE(michiel): Auto-detect platform
//-
#if !MI_PLATFORM_LINUX && !MI_PLATFORM_WIN32 && !MI_PLATFORM_APPLE
#if (defined(__linux__ ) && __linux__) || (defined(linux) && linux)
#undef  MI_PLATFORM_LINUX
#define MI_PLATFORM_LINUX 1
#elif (defined(_WIN32) && _WIN32) || (defined(_WIN64) && _WIN64)
#undef  MI_PLATFORM_WIN32
#define MI_PLATFORM_WIN32 1
#elif defined( __APPLE__ ) &&  __APPLE__
#undef  MI_PLATFORM_APPLE
#define MI_PLATFORM_APPLE 1
#endif
#endif

#endif //MI_TESTING_DEFINES_H
