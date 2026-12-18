//
// NOTE(michiel): TESTING FRAMEWORK FOR C/C++ PROJECTS
//
//
// Read the first comments if you want to know how to use this. See the humboldt/test directory for some examples.
//

// NOTE(michiel): For all test cases the arguments will be evaluated only once!
// Convention is the expected result first and then the value to be tested

// NOTE(michiel): There are 'expect' and 'assert' versions for inspecting a value. The expect versions will continue
// the test run after a failure. The assert versions will abort the current run.

// NOTE(michiel): These are all macros so that the __FILE__ and __LINE__ will point you to the place where the error
// happened.

// NOTE(michiel): Boolean, arguments will be converted to true/false
// test_expect_equal_bool(a, b)
// test_assert_equal_bool(a, b)
// NOTE(michiel): Integers, arguments will be converted to appropiate type
// test_expect_equal_u8(a, b)
// test_assert_equal_u8(a, b)
// test_expect_equal_u16(a, b)
// test_assert_equal_u16(a, b)
// test_expect_equal_u32(a, b)
// test_assert_equal_u32(a, b)
// test_expect_equal_u64(a, b)
// test_assert_equal_u64(a, b)
// test_expect_equal_i8(a, b)
// test_assert_equal_i8(a, b)
// test_expect_equal_i16(a, b)
// test_assert_equal_i16(a, b)
// test_expect_equal_i32(a, b)
// test_assert_equal_i32(a, b)
// test_expect_equal_i64(a, b)
// test_assert_equal_i64(a, b)
// test_expect_equal_f32(a, b)
// test_assert_equal_f32(a, b)
// test_expect_equal_f64(a, b)
// test_assert_equal_f64(a, b)
// test_expect_almost_equal_f32(a, b, ...)
// test_assert_almost_equal_f32(a, b, ...)
// test_expect_almost_equal_f64(a, b, ...)
// test_assert_almost_equal_f64(a, b, ...)
// test_expect_equal_cstring(a, b)
// test_assert_equal_cstring(a, b)
// test_expect_equal_string(aLen, a, bLen, b)
// test_assert_equal_string(aLen, a, bLen, b)
// test_expect_equal_pointer(a, b)
// test_assert_equal_pointer(a, b)
// NOTE(michiel): Only for printing are these different from the previous (will be compared as unsigned types)
// test_expect_equal_hex8(a, b)
// test_assert_equal_hex8(a, b)
// test_expect_equal_hex16(a, b)
// test_assert_equal_hex16(a, b)
// test_expect_equal_hex32(a, b)
// test_assert_equal_hex32(a, b)
// test_expect_equal_hex64(a, b)
// test_assert_equal_hex64(a, b)

// NOTE(michiel): Array versions, these will iterate over and compare all the values
// test_expect_equal_array_u8(count, a, b)
// test_assert_equal_array_u8(count, a, b)
// test_expect_equal_array_u16(count, a, b)
// test_assert_equal_array_u16(count, a, b)
// test_expect_equal_array_u32(count, a, b)
// test_assert_equal_array_u32(count, a, b)
// test_expect_equal_array_u64(count, a, b)
// test_assert_equal_array_u64(count, a, b)
// test_expect_equal_array_i8(count, a, b)
// test_assert_equal_array_i8(count, a, b)
// test_expect_equal_array_i16(count, a, b)
// test_assert_equal_array_i16(count, a, b)
// test_expect_equal_array_i32(count, a, b)
// test_assert_equal_array_i32(count, a, b)
// test_expect_equal_array_i64(count, a, b)
// test_assert_equal_array_i64(count, a, b)
// test_expect_equal_array_f32(count, a, b)
// test_assert_equal_array_f32(count, a, b)
// test_expect_equal_array_f64(count, a, b)
// test_assert_equal_array_f64(count, a, b)
// test_expect_almost_equal_array_f32(count, a, b, ...)
// test_assert_almost_equal_array_f32(count, a, b, ...)
// test_expect_almost_equal_array_f64(count, a, b, ...)
// test_assert_almost_equal_array_f64(count, a, b, ...)
// test_expect_equal_array_pointer(count, a, b)
// test_assert_equal_array_pointer(count, a, b)
// test_expect_equal_array_hex8(count, a, b)
// test_assert_equal_array_hex8(count, a, b)
// test_expect_equal_array_hex16(count, a, b)
// test_assert_equal_array_hex16(count, a, b)
// test_expect_equal_array_hex32(count, a, b)
// test_assert_equal_array_hex32(count, a, b)
// test_expect_equal_array_hex64(count, a, b)
// test_assert_equal_array_hex64(count, a, b)

// NOTE(michiel): Check functions on signal generation, such as on dereferencing a zero pointer.
// All test_asserts expect a single statement to wrap (such as a function).
// NOTE(michiel): Catch all assert
// test_assert_crash(f)
// NOTE(michiel): Illegal instruction
// test_assert_illegal(f)
// NOTE(michiel): Trap instruction (used mainly in debugging, but an assert may fire this in some implementations)
// test_assert_trap(f)
// NOTE(michiel): The abort signal
// test_assert_abort(f)
// NOTE(michiel): A floating point exception
// test_assert_floating_point_error(f)
// NOTE(michiel): Catch segfaults (invalid access on memory)
// test_assert_segfault(f)
// NOTE(michiel): Catch both the illegal instruction and segfault, it depends if we assign to a zero pointer or not
// which signal we may get
// test_assert_zero_deref(f)

// NOTE(michiel): Helper function if files need to be read
// mit_str mit_read_entire_file(mit_arena *memory, mit_str filename);

// NOTE(michiel): Define your test runs with this macro:
// TEST_RUN(suite, run)
//     suite: a name to group the different runs by, this will be used to generate function names, so no spaces
//     run: the name for the run, also used in generating function names
// NOTE(michiel): If you need a structure to be setup for all the runs, which is the same every time, use a fixture.
// If you decide on a fixture, make sure you both define a setup and a teardown function, even when they are empty
// TEST_FIXTURE_SETUP(struct)
//     struct: the name of the struct that will be used to pass into the runs grouped by this fixture
// TEST_FIXTURE_TEARDOWN(struct)
//     struct: the same name as the fixture setup
// TEST_RUN_FIXTURE(struct, run)
//     struct: still the name of the fixture struct to use
//     run: the name for the run, this will be used to generate function names, so no spaces

// NOTE(michiel): Call signs of runs:
// TEST_RUN:              void name(mit_arena *memory)
// TEST_FIXTURE_SETUP:    void name(mit_arena *memory, FixtureStruct *fixture)
// TEST_FIXTURE_TEARDOWN: void name(mit_arena *memory, FixtureStruct *fixture)
// TEST_RUN_FIXTURE:      void name(mit_arena *memory, FixtureStruct *fixture)

// NOTE(michiel): To just call all your tests in the current file use TEST_RUN_MAIN() at the end of the file, otherwise you can call
// test_run_main(argc, argv) yourself.

#ifndef MI_TESTING_H
#define MI_TESTING_H

#include <stdint.h>
#include "./mi_testing_defines.h"

#if MI_PLATFORM_WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
volatile mit_f64 gDummyWinDouble = 0.0;
#define sigsetjmp(x, y)     setjmp(x)
#define siglongjmp(x, y)    longjmp(x, y)
#include <setjmpex.h>
#else
#include <sys/types.h>
#include <errno.h>  // errno
#include <unistd.h>
#endif
#include <stdarg.h>
#include <string.h> // strerror
#include <time.h>
#include <signal.h>
#include <setjmp.h>

#include <stdio.h>
#include <stdlib.h>

#undef exit_program
#define exit_program test_exit_program

//
// NOTE(michiel): Standard types tests
//

#define test_assert_equal_bool(a, b) \
    do { \
        mit_b32 aCheck = !!(a); \
        mit_b32 bCheck = !!(b); \
        test_assertion(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", %s == %s", aCheck ? "true" : "false", bCheck ? "true" : "false"); \
    } while (0)

#define test_assert_equal_u8(a, b) \
    do { \
        mit_u8 aCheck = a; \
        mit_u8 bCheck = b; \
        test_assertion(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", %u == %u", (mit_u32)aCheck, (mit_u32)bCheck); \
    } while (0)
#define test_assert_equal_u16(a, b) \
    do { \
        mit_u16 aCheck = a; \
        mit_u16 bCheck = b; \
        test_assertion(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", %u == %u", (mit_u32)aCheck, (mit_u32)bCheck); \
    } while (0)
#define test_assert_equal_u32(a, b) \
    do { \
        mit_u32 aCheck = a; \
        mit_u32 bCheck = b; \
        test_assertion(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", %u == %u", aCheck, bCheck); \
    } while (0)
#define test_assert_equal_u64(a, b) \
    do { \
        mit_u64 aCheck = a; \
        mit_u64 bCheck = b; \
        test_assertion(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", %lu == %lu", aCheck, bCheck); \
    } while (0)

#define test_assert_equal_i8(a, b) \
    do { \
        mit_i8 aCheck = a; \
        mit_i8 bCheck = b; \
        test_assertion(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", %d == %d", (mit_i32)aCheck, (mit_i32)bCheck); \
    } while (0)
#define test_assert_equal_i16(a, b) \
    do { \
        mit_i16 aCheck = a; \
        mit_i16 bCheck = b; \
        test_assertion(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", %d == %d", (mit_i32)aCheck, (mit_i32)bCheck); \
    } while (0)
#define test_assert_equal_i32(a, b) \
    do { \
        mit_i32 aCheck = a; \
        mit_i32 bCheck = b; \
        test_assertion(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", %d == %d", aCheck, bCheck); \
    } while (0)
#define test_assert_equal_i64(a, b) \
    do { \
        mit_i64 aCheck = a; \
        mit_i64 bCheck = b; \
        test_assertion(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", %ld == %ld", aCheck, bCheck); \
    } while (0)

#define test_assert_equal_f32(a, b) \
    do { \
        mit_f32 aCheck = a; \
        mit_f32 bCheck = b; \
        test_assertion(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", %f == %f", (mit_f64)aCheck, (mit_f64)bCheck); \
    } while (0)
#define test_assert_equal_f64(a, b) \
    do { \
        mit_f64 aCheck = a; \
        mit_f64 bCheck = b; \
        test_assertion(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", %f == %f", aCheck, bCheck); \
    } while (0)
#define test_assert_almost_equal_f32(a, b, ...) \
    do { \
        mit_f32 aCheck = a; \
        mit_f32 bCheck = b; \
        test_assertion(mit_almost_equal32(aCheck, bCheck, ## __VA_ARGS__), false, __FILE__, __LINE__, \
        #a " ~= " #b ", %f ~= %f", (mit_f64)aCheck, (mit_f64)bCheck); \
    } while (0)
#define test_assert_almost_equal_f64(a, b, ...) \
    do { \
        mit_f64 aCheck = a; \
        mit_f64 bCheck = b; \
        test_assertion(mit_almost_equal64(aCheck, bCheck, ## __VA_ARGS__), false, __FILE__, __LINE__, \
        #a " ~= " #b ", %f ~= %f", aCheck, bCheck); \
    } while (0)

#define test_assert_equal_cstring(a, b) \
    do { \
        mit_str aCheck = mit_cstr(a); \
        mit_str bCheck = mit_cstr(b); \
        test_assertion(mit_str_equal(aCheck, bCheck), false, __FILE__, __LINE__, \
        #a " == " #b ", %.*s == %.*s", aCheck.len, aCheck.buf, bCheck.len, bCheck.buf); \
    } while (0)
#define test_assert_equal_string(aLen, a, bLen, b) \
    do { \
        mit_str aCheck = mit_str_len(aLen, a); \
        mit_str bCheck = mit_str_len(bLen, b); \
        test_assertion(mit_str_equal(aCheck, bCheck), false, __FILE__, __LINE__, \
        #a " == " #b ", %.*s == %.*s", aCheck.len, aCheck.buf, bCheck.len, bCheck.buf); \
    } while (0)
#define test_assert_equal_pointer(a, b) \
    do { \
        void *aCheck = (void *)a; \
        void *bCheck = (void *)b; \
        test_assertion(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", %p == %p", aCheck, bCheck); \
    } while (0)

#define test_assert_equal_hex8(a, b) \
    do { \
        mit_u8 aCheck = a; \
        mit_u8 bCheck = b; \
        test_assertion(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", 0x%02X == 0x%02X", (mit_u32)aCheck, (mit_u32)bCheck); \
    } while (0)
#define test_assert_equal_hex16(a, b) \
    do { \
        mit_u16 aCheck = a; \
        mit_u16 bCheck = b; \
        test_assertion(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", 0x%04X == 0x%04X", (mit_u32)aCheck, (mit_u32)bCheck); \
    } while (0)
#define test_assert_equal_hex32(a, b) \
    do { \
        mit_u32 aCheck = a; \
        mit_u32 bCheck = b; \
        test_assertion(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", 0x%08X == 0x%08X", aCheck, bCheck); \
    } while (0)
#define test_assert_equal_hex64(a, b) \
    do { \
        mit_u64 aCheck = a; \
        mit_u64 bCheck = b; \
        test_assertion(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", 0x%016lX == 0x%016lX", aCheck, bCheck); \
    } while (0)

// NOTE(michiel): Expect, will continue with testing in the same run afterwards
#define test_expect_equal_bool(a, b) \
    do { \
        mit_b32 aCheck = !!(a); \
        mit_b32 bCheck = !!(b); \
        test_expectation(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", %s == %s", aCheck ? "true" : "false", bCheck ? "true" : "false"); \
    } while (0)

#define test_expect_equal_u8(a, b) \
    do { \
        mit_u8 aCheck = a; \
        mit_u8 bCheck = b; \
        test_expectation(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", %u == %u", (mit_u32)aCheck, (mit_u32)bCheck); \
    } while (0)
#define test_expect_equal_u16(a, b) \
    do { \
        mit_u16 aCheck = a; \
        mit_u16 bCheck = b; \
        test_expectation(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", %u == %u", (mit_u32)aCheck, (mit_u32)bCheck); \
    } while (0)
#define test_expect_equal_u32(a, b) \
    do { \
        mit_u32 aCheck = a; \
        mit_u32 bCheck = b; \
        test_expectation(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", %u == %u", aCheck, bCheck); \
    } while (0)
#define test_expect_equal_u64(a, b) \
    do { \
        mit_u64 aCheck = a; \
        mit_u64 bCheck = b; \
        test_expectation(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", %lu == %lu", aCheck, bCheck); \
    } while (0)

#define test_expect_equal_i8(a, b) \
    do { \
        mit_i8 aCheck = a; \
        mit_i8 bCheck = b; \
        test_expectation(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", %d == %d", (mit_i32)aCheck, (mit_i32)bCheck); \
    } while (0)
#define test_expect_equal_i16(a, b) \
    do { \
        mit_i16 aCheck = a; \
        mit_i16 bCheck = b; \
        test_expectation(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", %d == %d", (mit_i32)aCheck, (mit_i32)bCheck); \
    } while (0)
#define test_expect_equal_i32(a, b) \
    do { \
        mit_i32 aCheck = a; \
        mit_i32 bCheck = b; \
        test_expectation(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", %d == %d", aCheck, bCheck); \
    } while (0)
#define test_expect_equal_i64(a, b) \
    do { \
        mit_i64 aCheck = a; \
        mit_i64 bCheck = b; \
        test_expectation(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", %ld == %ld", aCheck, bCheck); \
    } while (0)

#define test_expect_equal_f32(a, b) \
    do { \
        mit_f32 aCheck = a; \
        mit_f32 bCheck = b; \
        test_expectation(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", %f == %f", (mit_f64)aCheck, (mit_f64)bCheck); \
    } while (0)
#define test_expect_equal_f64(a, b) \
    do { \
        mit_f64 aCheck = a; \
        mit_f64 bCheck = b; \
        test_expectation(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", %f == %f", aCheck, bCheck); \
    } while (0)
#define test_expect_almost_equal_f32(a, b, ...) \
    do { \
        mit_f32 aCheck = a; \
        mit_f32 bCheck = b; \
        test_expectation(mit_almost_equal32(aCheck, bCheck, ## __VA_ARGS__), false, __FILE__, __LINE__, \
        #a " ~= " #b ", %f ~= %f", (f64)aCheck, (f64)bCheck); \
    } while (0)
#define test_expect_almost_equal_f64(a, b, ...) \
    do { \
        mit_f64 aCheck = a; \
        mit_f64 bCheck = b; \
        test_expectation(mit_almost_equal64(aCheck, bCheck, ## __VA_ARGS__), false, __FILE__, __LINE__, \
        #a " ~= " #b ", %f ~= %f", aCheck, bCheck); \
    } while (0)

#define test_expect_equal_cstring(a, b) \
    do { \
        mit_str aCheck = mit_cstr(a); \
        mit_str bCheck = mit_cstr(b); \
        test_expectation(mit_str_equal(aCheck, bCheck), false, __FILE__, __LINE__, \
        #a " == " #b ", %.*s == %.*s", aCheck.len, aCheck.buf, bCheck.len, bCheck.buf); \
    } while (0)
#define test_expect_equal_string(aLen, a, bLen, b) \
    do { \
        mit_str aCheck = mit_str_len(aLen, a); \
        mit_str bCheck = mit_str_len(bLen, b); \
        test_expectation(mit_str_equal(aCheck, bCheck), false, __FILE__, __LINE__, \
        #a " == " #b ", %.*s == %.*s", aCheck.len, aCheck.buf, bCheck.len, bCheck.buf); \
    } while (0)
#define test_expect_equal_pointer(a, b) \
    do { \
        void *aCheck = (void *)a; \
        void *bCheck = (void *)b; \
        test_expectation(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", %p == %p", aCheck, bCheck); \
    } while (0)

#define test_expect_equal_hex8(a, b) \
    do { \
        mit_u8 aCheck = a; \
        mit_u8 bCheck = b; \
        test_expectation(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", 0x%02X == 0x%02X", (mit_u32)aCheck, (mit_u32)bCheck); \
    } while (0)
#define test_expect_equal_hex16(a, b) \
    do { \
        mit_u16 aCheck = a; \
        mit_u16 bCheck = b; \
        test_expectation(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", 0x%04X == 0x%04X", (mit_u32)aCheck, (mit_u32)bCheck); \
    } while (0)
#define test_expect_equal_hex32(a, b) \
    do { \
        mit_u32 aCheck = a; \
        mit_u32 bCheck = b; \
        test_expectation(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", 0x%08X == 0x%08X", aCheck, bCheck); \
    } while (0)
#define test_expect_equal_hex64(a, b) \
    do { \
        mit_u64 aCheck = a; \
        mit_u64 bCheck = b; \
        test_expectation(aCheck == bCheck, false, __FILE__, __LINE__, \
        #a " == " #b ", 0x%016lX == 0x%016lX", aCheck, bCheck); \
    } while (0)

//
// NOTE(michiel): Array tests
//

#define test_assert_equal_array_u8(count, a, b) \
    do { \
        mit_u8 *aCheck = (mit_u8 *)(a); \
        mit_u8 *bCheck = (mit_u8 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_assertion(*aCheck == *bCheck, false, __FILE__, __LINE__, \
                           "(index %u): " #a " == " #b ", %u == %u", index, (mit_u32)*aCheck, (mit_u32)*bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)
#define test_assert_equal_array_u16(count, a, b) \
    do { \
        mit_u16 *aCheck = (mit_u16 *)(a); \
        mit_u16 *bCheck = (mit_u16 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_assertion(*aCheck == *bCheck, false, __FILE__, __LINE__, \
                           "(index %u): " #a " == " #b ", %u == %u", index, (mit_u32)*aCheck, (mit_u32)*bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)
#define test_assert_equal_array_u32(count, a, b) \
    do { \
        mit_u32 *aCheck = (mit_u32 *)(a); \
        mit_u32 *bCheck = (mit_u32 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_assertion(*aCheck == *bCheck, false, __FILE__, __LINE__, \
                           "(index %u): " #a " == " #b ", %u == %u", index, *aCheck, *bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)
#define test_assert_equal_array_u64(count, a, b) \
    do { \
        mit_u64 *aCheck = (mit_u64 *)(a); \
        mit_u64 *bCheck = (mit_u64 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_assertion(*aCheck == *bCheck, false, __FILE__, __LINE__, \
                           "(index %u): " #a " == " #b ", %lu == %lu", index, *aCheck, *bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)

#define test_assert_equal_array_i8(count, a, b) \
    do { \
        mit_i8 *aCheck = (mit_i8 *)(a); \
        mit_i8 *bCheck = (mit_i8 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_assertion(*aCheck == *bCheck, false, __FILE__, __LINE__, \
                           "(index %u): " #a " == " #b ", %d == %d", index, (mit_i32)*aCheck, (mit_i32)*bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)
#define test_assert_equal_array_i16(count, a, b) \
    do { \
        mit_i16 *aCheck = (mit_i16 *)(a); \
        mit_i16 *bCheck = (mit_i16 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_assertion(*aCheck == *bCheck, false, __FILE__, __LINE__, \
                           "(index %u): " #a " == " #b ", %d == %d", index, (mit_i32)*aCheck, (mit_i32)*bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)
#define test_assert_equal_array_i32(count, a, b) \
    do { \
        mit_i32 *aCheck = (mit_i32 *)(a); \
        mit_i32 *bCheck = (mit_i32 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_assertion(*aCheck == *bCheck, false, __FILE__, __LINE__, \
                           "(index %u): " #a " == " #b ", %d == %d", index, *aCheck, *bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)
#define test_assert_equal_array_i64(count, a, b) \
    do { \
        mit_i64 *aCheck = (mit_i64 *)(a); \
        mit_i64 *bCheck = (mit_i64 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_assertion(*aCheck == *bCheck, false, __FILE__, __LINE__, \
                           "(index %u): " #a " == " #b ", %ld == %ld", index, *aCheck, *bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)

#define test_assert_equal_array_f32(count, a, b) \
    do { \
        mit_f32 *aCheck = (mit_f32 *)(a); \
        mit_f32 *bCheck = (mit_f32 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_assertion(*aCheck == *bCheck, false, __FILE__, __LINE__, \
                           "(index %u): " #a " == " #b ", %f == %f", index, (mit_f64)*aCheck, (mit_f64)*bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)
#define test_assert_equal_array_f64(count, a, b) \
    do { \
        mit_f64 *aCheck = (mit_f64 *)(a); \
        mit_f64 *bCheck = (mit_f64 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_assertion(*aCheck == *bCheck, false, __FILE__, __LINE__, \
                           "(index %u): " #a " == " #b ", %f == %f", index, *aCheck, *bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)
#define test_assert_almost_equal_array_f32(count, a, b, ...) \
    do { \
        mit_f32 *aCheck = (mit_f32 *)(a); \
        mit_f32 *bCheck = (mit_f32 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_assertion(mit_almost_equal32(*aCheck, *bCheck, ## __VA_ARGS__), false, __FILE__, __LINE__, \
                           "(index %u): " #a " == " #b ", %f == %f", index, (mit_f64)*aCheck, (mit_f64)*bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)
#define test_assert_almost_equal_array_f64(count, a, b, ...) \
    do { \
        mit_f64 *aCheck = (mit_f64 *)(a); \
        mit_f64 *bCheck = (mit_f64 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_assertion(mit_almost_equal64(*aCheck, *bCheck, ## __VA_ARGS__), false, __FILE__, __LINE__, \
                           "(index %u): " #a " == " #b ", %f == %f", index, *aCheck, *bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)

#define test_assert_equal_array_pointer(count, a, b) \
    do { \
        void **aCheck = (void **)(a); \
        void **bCheck = (void **)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_assertion(*aCheck == *bCheck, false, __FILE__, __LINE__, \
                           "(index %u): " #a " == " #b ", %p == %p", index, *aCheck, *bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)

#define test_assert_equal_array_hex8(count, a, b) \
    do { \
        mit_u8 *aCheck = (mit_u8 *)(a); \
        mit_u8 *bCheck = (mit_u8 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_assertion(*aCheck == *bCheck, false, __FILE__, __LINE__, \
                           "(index %u): " #a " == " #b ", 0x%02X == 0x%02X", index, *aCheck, *bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)
#define test_assert_equal_array_hex16(count, a, b) \
    do { \
        mit_u16 *aCheck = (mit_u16 *)(a); \
        mit_u16 *bCheck = (mit_u16 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_assertion(*aCheck == *bCheck, false, __FILE__, __LINE__, \
                           "(index %u): " #a " == " #b ", 0x%04X == 0x%04X", index, *aCheck, *bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)
#define test_assert_equal_array_hex32(count, a, b) \
    do { \
        mit_u32 *aCheck = (mit_u32 *)(a); \
        mit_u32 *bCheck = (mit_u32 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_assertion(*aCheck == *bCheck, false, __FILE__, __LINE__, \
                           "(index %u): " #a " == " #b ", 0x%08X == 0x%08X", index, *aCheck, *bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)
#define test_assert_equal_array_hex64(count, a, b) \
    do { \
        mit_u64 *aCheck = (mit_u64 *)(a); \
        mit_u64 *bCheck = (mit_u64 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_assertion(*aCheck == *bCheck, false, __FILE__, __LINE__, \
                           "(index %u): " #a " == " #b ", 0x%016lX == 0x%016lX", index, *aCheck, *bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)

// NOTE(michiel): Expect, will continue testing in the same run afterwards
#define test_expect_equal_array_u8(count, a, b) \
    do { \
        mit_u8 *aCheck = (mit_u8 *)(a); \
        mit_u8 *bCheck = (mit_u8 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_expectation(*aCheck == *bCheck, false, __FILE__, __LINE__, \
                             "(index %u): " #a " == " #b ", %u == %u", index, (mit_u32)*aCheck, (mit_u32)*bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)
#define test_expect_equal_array_u16(count, a, b) \
    do { \
        mit_u16 *aCheck = (mit_u16 *)(a); \
        mit_u16 *bCheck = (mit_u16 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_expectation(*aCheck == *bCheck, false, __FILE__, __LINE__, \
                             "(index %u): " #a " == " #b ", %u == %u", index, (mit_u32)*aCheck, (mit_u32)*bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)
#define test_expect_equal_array_u32(count, a, b) \
    do { \
        mit_u32 *aCheck = (mit_u32 *)(a); \
        mit_u32 *bCheck = (mit_u32 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_expectation(*aCheck == *bCheck, false, __FILE__, __LINE__, \
                             "(index %u): " #a " == " #b ", %u == %u", index, *aCheck, *bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)
#define test_expect_equal_array_u64(count, a, b) \
    do { \
        mit_u64 *aCheck = (mit_u64 *)(a); \
        mit_u64 *bCheck = (mit_u64 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_expectation(*aCheck == *bCheck, false, __FILE__, __LINE__, \
                             "(index %u): " #a " == " #b ", %lu == %lu", index, *aCheck, *bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)

#define test_expect_equal_array_i8(count, a, b) \
    do { \
        mit_i8 *aCheck = (mit_i8 *)(a); \
        mit_i8 *bCheck = (mit_i8 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_expectation(*aCheck == *bCheck, false, __FILE__, __LINE__, \
                             "(index %u): " #a " == " #b ", %d == %d", index, (mit_i32)*aCheck, (mit_i32)*bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)
#define test_expect_equal_array_i16(count, a, b) \
    do { \
        mit_i16 *aCheck = (mit_i16 *)(a); \
        mit_i16 *bCheck = (mit_i16 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_expectation(*aCheck == *bCheck, false, __FILE__, __LINE__, \
                             "(index %u): " #a " == " #b ", %d == %d", index, (mit_i32)*aCheck, (mit_i32)*bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)
#define test_expect_equal_array_i32(count, a, b) \
    do { \
        mit_i32 *aCheck = (mit_i32 *)(a); \
        mit_i32 *bCheck = (mit_i32 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_expectation(*aCheck == *bCheck, false, __FILE__, __LINE__, \
                             "(index %u): " #a " == " #b ", %d == %d", index, *aCheck, *bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)
#define test_expect_equal_array_i64(count, a, b) \
    do { \
        mit_i64 *aCheck = (mit_i64 *)(a); \
        mit_i64 *bCheck = (mit_i64 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_expectation(*aCheck == *bCheck, false, __FILE__, __LINE__, \
                             "(index %u): " #a " == " #b ", %ld == %ld", index, *aCheck, *bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)

#define test_expect_equal_array_f32(count, a, b) \
    do { \
        mit_f32 *aCheck = (mit_f32 *)(a); \
        mit_f32 *bCheck = (mit_f32 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_expectation(*aCheck == *bCheck, false, __FILE__, __LINE__, \
                             "(index %u): " #a " == " #b ", %f == %f", index, (mit_f64)*aCheck, (mit_f64)*bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)
#define test_expect_equal_array_f64(count, a, b) \
    do { \
        mit_f64 *aCheck = (mit_f64 *)(a); \
        mit_f64 *bCheck = (mit_f64 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_expectation(*aCheck == *bCheck, false, __FILE__, __LINE__, \
                             "(index %u): " #a " == " #b ", %f == %f", index, *aCheck, *bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)
#define test_expect_almost_equal_array_f32(count, a, b, ...) \
    do { \
        mit_f32 *aCheck = (mit_f32 *)(a); \
        mit_f32 *bCheck = (mit_f32 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_expectation(mit_almost_equal32(*aCheck, *bCheck, ## __VA_ARGS__), false, __FILE__, __LINE__, \
                             "(index %u): " #a " == " #b ", %f == %f", index, (mit_f64)*aCheck, (mit_f64)*bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)
#define test_expect_almost_equal_array_f64(count, a, b, ...) \
    do { \
        mit_f64 *aCheck = (mit_f64 *)(a); \
        mit_f64 *bCheck = (mit_f64 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_expectation(mit_almost_equal64(*aCheck, *bCheck, ## __VA_ARGS__), false, __FILE__, __LINE__, \
                             "(index %u): " #a " == " #b ", %f == %f", index, *aCheck, *bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)

#define test_expect_equal_array_pointer(count, a, b) \
    do { \
        void **aCheck = (void **)(a); \
        void **bCheck = (void **)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_expectation(*aCheck == *bCheck, false, __FILE__, __LINE__, \
                             "(index %u): " #a " == " #b ", %p == %p", index, *aCheck, *bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)

#define test_expect_equal_array_hex8(count, a, b) \
    do { \
        mit_u8 *aCheck = (mit_u8 *)(a); \
        mit_u8 *bCheck = (mit_u8 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_expectation(*aCheck == *bCheck, false, __FILE__, __LINE__, \
                             "(index %u): " #a " == " #b ", 0x%02X == 0x%02X", index, (mit_u32)*aCheck, (mit_u32)*bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)
#define test_expect_equal_array_hex16(count, a, b) \
    do { \
        mit_u16 *aCheck = (mit_u16 *)(a); \
        mit_u16 *bCheck = (mit_u16 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_expectation(*aCheck == *bCheck, false, __FILE__, __LINE__, \
                             "(index %u): " #a " == " #b ", 0x%04X == 0x%04X", index, (mit_u32)*aCheck, (mit_u32)*bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)
#define test_expect_equal_array_hex32(count, a, b) \
    do { \
        mit_u32 *aCheck = (mit_u32 *)(a); \
        mit_u32 *bCheck = (mit_u32 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_expectation(*aCheck == *bCheck, false, __FILE__, __LINE__, \
                             "(index %u): " #a " == " #b ", 0x%08X == 0x%08X", index, *aCheck, *bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)
#define test_expect_equal_array_hex64(count, a, b) \
    do { \
        mit_u64 *aCheck = (mit_u64 *)(a); \
        mit_u64 *bCheck = (mit_u64 *)(b); \
        for (mit_u64 index = 0; index < count; ++index) { \
            test_expectation(*aCheck == *bCheck, false, __FILE__, __LINE__, \
                             "(index %u): " #a " == " #b ", 0x%016lX == 0x%016lX", index, *aCheck, *bCheck); \
            ++aCheck; \
            ++bCheck; \
        } \
    } while (0)

//
// NOTE(michiel): Exception tests
//

#define test_assert_crash(f) \
    do { \
        gMitContext->expectFail = true; \
        mit_b32 asserted; \
        if (sigsetjmp(gMitContext->failContext, 1) == 0) { \
            f; \
            asserted = true; \
        } else { \
            asserted = false; \
        } \
        test_assertion(asserted, true, __FILE__, __LINE__, #f " did not crash."); \
    } while (0)

#define test_assert_illegal(f) \
    do { \
        gMitContext->expectFail = true; \
        mit_b32 asserted; \
        switch (sigsetjmp(gMitContext->failContext, 1)) { \
            case 0: { f; asserted = true; } break; \
            case SIGILL: { asserted = false; } break; \
            default: { asserted = true; } break; \
        } \
        test_assertion(asserted, true, __FILE__, __LINE__, #f " did not crash."); \
    } while (0)

#define test_assert_trap(f) \
    do { \
        gMitContext->expectFail = true; \
        mit_b32 asserted; \
        switch (sigsetjmp(gMitContext->failContext, 1)) { \
            case 0: { f; asserted = true; } break; \
            case SIGTRAP: { asserted = false; } break; \
            default: { asserted = true; } break; \
        } \
        test_assertion(asserted, true, __FILE__, __LINE__, #f " did not crash."); \
    } while (0)

#define test_assert_abort(f) \
    do { \
        gMitContext->expectFail = true; \
        mit_b32 asserted; \
        switch (sigsetjmp(gMitContext->failContext, 1)) { \
            case 0: { f; asserted = true; } break; \
            case SIGABRT: { asserted = false; } break; \
            default: { asserted = true; } break; \
        } \
        test_assertion(asserted, true, __FILE__, __LINE__, #f " did not crash."); \
    } while (0)

#define test_assert_floating_point_error(f) \
    do { \
        gMitContext->expectFail = true; \
        mit_b32 asserted; \
        switch (sigsetjmp(gMitContext->failContext, 1)) { \
            case 0: { f; asserted = true; } break; \
            case SIGFPE: { asserted = false; } break; \
            default: { asserted = true; } break; \
        } \
        test_assertion(asserted, true, __FILE__, __LINE__, #f " did not crash."); \
    } while (0)

#define test_assert_segfault(f) \
    do { \
        gMitContext->expectFail = true; \
        mit_b32 asserted; \
        switch (sigsetjmp(gMitContext->failContext, 1)) { \
            case 0: { f; asserted = true; } break; \
            case SIGSEGV: { asserted = false; } break; \
            default: { asserted = true; } break; \
        } \
        test_assertion(asserted, true, __FILE__, __LINE__, #f " did not crash."); \
    } while (0)

#define test_assert_zero_deref(f) \
    do { \
        gMitContext->expectFail = true; \
        mit_b32 asserted; \
        switch (sigsetjmp(gMitContext->failContext, 1)) { \
            case 0: { f; asserted = true; } break; \
            case SIGILL: \
            case SIGSEGV: { asserted = false; } break; \
            default: { asserted = true; } break; \
        } \
        test_assertion(asserted, true, __FILE__, __LINE__, #f " did not crash."); \
    } while (0)

#define mit_almost_equal32(...) mit_almost_equal32_((mit_almost_equal32_args){__VA_ARGS__})
#define mit_almost_equal64(...) mit_almost_equal64_((mit_almost_equal64_args){__VA_ARGS__})

typedef struct mit_arena_block {
    mit_u8 *end;
    struct mit_arena_block *prev;
} mit_arena_block;
typedef struct mit_arena {
    mit_arena_block *block;
    mit_u8 *at;
} mit_arena;

typedef void mit_test_runner(mit_arena *);
typedef struct mit_run
{
    mit_str name;
    mit_u32 suiteIndex;
    mit_u32 failCount;
    mit_test_runner *f;
} mit_run;

typedef struct mit_suite
{
    mit_str name;
    mit_u32 failCount;

    mit_u32 maxRunCount;
    mit_u32 runCount;
    mit_run *runs;
} mit_suite;

typedef struct mit_context
{
    mit_run *currentRun;
    jmp_buf runContext;   // NOTE(michiel): To return to the current run_test function in case of assert failures
    mit_b32 expectFail;
    jmp_buf failContext;  // NOTE(michiel): To return to the current test_assert in case a failure is expected

    mit_arena allRunsMemory;
    mit_arena fixtureMemory;
    mit_arena runMemory;

    mit_u32 maxSuiteCount;
    mit_u32 suiteCount;
    mit_suite *suites;
} mit_context;

mit_glbl mit_context gMitContext_;
mit_glbl mit_context *gMitContext = &gMitContext_;

mit_func mit_run *mit_create_test_run(mit_str suiteName, mit_str runName, mit_test_runner *function);

//
// NOTE(michiel): Create a REGISTER_FUNC macro, for c++, MSVC c-code and gcc/clang c-code
//
#if MI_USE_CPLUSPLUS

#define REGISTER_FUNC(base, function) \
    mit_func void base##_##function##_register(void); \
    struct MitRunInit_##base##_##function { MitRunInit_##base##_##function() { base##_##function##_register(); } }; \
    mit_glbl MitRunInit_##base##_##function gMitRunInit_##base##_##function = {}; \
    mit_func void base##_##function##_register(void)

#elif MI_COMPILER_MSVC

#pragma section(".CRT$XCU",read)
#define INITIALIZER2_(f, p) \
    mit_func void f##_register(void); \
    __declspec(allocate(".CRT$XCU")) void (*MitRunInit_##f)(void) = f##_register; \
    __pragma(comment(linker,"/include:" p "MitRunInit_" #f)) \
    mit_func void base##_##function##_register(void)
#ifdef _WIN64
#define REGISTER_FUNC(base, function) INITIALIZER2_(base##_##function,"")
#else
#define REGISTER_FUNC(base, function) INITIALIZER2_(base##_##function,"_")
#endif

#else

#define REGISTER_FUNC(base, function) \
    mit_func void base##_##function##_register(void) __attribute__((constructor)); \
    mit_func void base##_##function##_register(void)

#endif

#define TEST_RUN(set, function) \
    mit_func void set##_##function(mit_arena *memory); \
    mit_func void set##_##function##_run(mit_arena *memory); \
    REGISTER_FUNC(set, function) { \
        create_test_run(mit_cstr(#set), mit_cstr(#function), set##_##function); \
    } \
    mit_func void set##_##function(mit_arena *memory) { \
        set##_##function##_run(memory); \
    } \
    mit_func void set##_##function##_run(mit_arena *memory)

#define TEST_FIXTURE_SETUP(f)     \
    mit_func void f##_setup(mit_arena *memory, f *fixture)
#define TEST_FIXTURE_TEARDOWN(f)  \
    mit_func void f##_teardown(mit_arena *memory, f *fixture)

#define TEST_RUN_FIXTURE(fixt, function) \
    mit_func void fixt##_##function(mit_arena *memory); \
    mit_func void fixt##_##function##_run(mit_arena *, fixt *); \
    REGISTER_FUNC(fixt, function) { \
        create_test_run(mit_cstr(#fixt), mit_cstr(#function), fixt##_##function); \
    } \
    mit_func void fixt##_##function(mit_arena *memory) { \
        mit_arena *fixMemory = &gMitContext->fixtureMemory; \
        fixt *f = (fixt *)mit_allocate_size(fixMemory, sizeof(fixt)); \
        fixt##_setup(fixMemory, f); \
        fixt##_##function##_run(memory, f); \
        fixt##_teardown(fixMemory, f); \
        mit_clear_arena(fixMemory); \
    } \
    mit_func void fixt##_##function##_run(mit_arena *memory, fixt *fixture)

mit_func mit_i32 test_run_main(mit_i32 argc, char **argv);
#define TEST_RUN_MAIN() \
    int main(int argc, char **argv) \
    { \
        mit_i32 result = test_run_main(argc, argv); \
        return result; \
    }

// NOTE(michiel): Helper function if files need to be read
mit_func mit_str mit_read_entire_file(mit_arena *memory, mit_str filename);

// NOTE(michiel): All assertions should in the end go through this function
mit_func void test_assertion(mit_b32 asserted, mit_b32 shouldFail, char *file, mit_u32 lineNum, char *format, ...);
mit_func void test_expectation(mit_b32 expected, mit_b32 shouldFail, char *file, mit_u32 lineNum, char *format, ...);
// NOTE(michiel): Dummy function to convert the exit program to an abort
mit_func void test_exit_program(mit_i32 status);

#endif //MI_TESTING_H
