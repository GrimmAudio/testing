#if 0
g++ -o test-mi-cpp $0 -Wno-write-strings
exit 0
#endif

#include "mi_testing.h"
#include "mi_testing.c"

TEST_RUN(boolean, are_the_same) {
    int a = true;
    int b = false;
    test_expect_equal_bool(a, a);
    test_expect_equal_bool(b, b);
    test_assert_equal_bool(a, a);
    test_assert_equal_bool(b, b);
}

TEST_RUN(boolean, are_different) {
    int a = true;
    int b = false;
    test_expect_equal_bool(a, b);
    test_expect_equal_bool(b, a);
}

TEST_RUN(int, are_the_same) {
    int a = 3;
    int b = 4;
    test_expect_equal_i32(a, b - 1);
    test_expect_equal_i32(a, --b);
    test_assert_equal_i32(a, b);
}

TEST_RUN(errors, crash) {
    int *a = 0;
    test_assert_crash(*a = 5);
}

TEST_RUN(errors, derefence) {
    int *a = (int *)2913821;
    test_assert_segfault(*a = 5);
}

TEST_RUN(errors, zero_derefence) {
    int *a = 0;
    test_assert_zero_deref(*a = 5);
}

TEST_RUN(errors, should_not_crash) {
    int *a = 0;
    test_assert_crash(++a);
}

// TEST_RUN_MAIN()
int main(int argc, char **argv)
{
    mit_i32 result = test_run_main(argc, argv);
    test_print_line("NOTE: Two of these tests should fail!");
    return result;
}
