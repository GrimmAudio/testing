mit_func void *mit_allocate_size(mit_arena *memory, mit_i64 size)
{
    if (!memory->block || ((memory->block->end - memory->at) < size))
    {
        mit_i64 needed = (size < (16*1024*1024)) ? (16*1024*1024) : size; // NOTE(michiel): Blocks of 16MB
        mit_arena_block *newBlock = (mit_arena_block *)calloc(sizeof(mit_arena_block) + needed, 1);
        memory->at = (mit_u8 *)newBlock + sizeof(mit_arena_block);
        newBlock->end = memory->at + needed;
        newBlock->prev = memory->block;
        memory->block = newBlock;
    }
    void *result = memory->at;
    memory->at += size;
    memory->at = (mit_u8 *)mit_align_ptr_up(memory->at, 32); // NOTE(michiel): Always align on 32 bytes for now
    return result;
}

mit_func void mit_clear_arena(mit_arena *memory)
{
    while (memory->block) {
        mit_arena_block *block = memory->block;
        memory->block = block->prev;
        free(block);
    }
    memory->at = 0;
}

mit_func mit_str mit_str_len(mit_i64 len, char *buf)
{
    mit_str result = {0};
    result.len = len;
    result.buf = buf;
    return result;
}

mit_func mit_str mit_cstr(char *buf)
{
    mit_str result = {0};
    result.len = 0;
    result.buf = buf;
    while (buf && *buf++) {
        ++result.len;
    }
    return result;
}

mit_func mit_b32 mit_str_equal(mit_str a, mit_str b)
{
    mit_b32 result = a.len == b.len;
    if (result) {
        for (mit_i64 idx = 0; (idx < a.len) && result; ++idx) {
            result = a.buf[idx] == b.buf[idx];
        }
    }
    return result;
}

typedef struct mit_almost_equal32_args
{
    mit_f32 a;
    mit_f32 b;
    mit_f32 rel;
    mit_f32 abs;
} mit_almost_equal32_args;

mit_func mit_b32 mit_almost_equal32_(mit_almost_equal32_args args)
{
    args.rel = (args.rel == 0.0f) ? args.rel : 0x1.0p-23f;
    mit_f32 absolute  = (args.a < args.b) ? (args.b - args.a) : (args.a - args.b);
    mit_f32 absA      = (args.a < 0) ? -args.a : args.a;
    mit_f32 absB      = (args.b < 0) ? -args.b : args.b;
    mit_f32 maxAbs    = (absA > absB) ? absA : absB;
    mit_f32 relTol    = args.rel * maxAbs;
    mit_f32 tolerance = (relTol > args.abs) ? relTol : args.abs;
    mit_b32 result    = absolute <= tolerance;
    return result;
}

typedef struct mit_almost_equal64_args
{
    mit_f64 a;
    mit_f64 b;
    mit_f64 rel;
    mit_f64 abs;
} mit_almost_equal64_args;

mit_func mit_b32 mit_almost_equal64_(mit_almost_equal64_args args)
{
    args.rel = (args.rel == 0.0) ? args.rel : 0x1.0p-52;
    mit_f64 absolute  = (args.a < args.b) ? (args.b - args.a) : (args.a - args.b);
    mit_f64 absA      = (args.a < 0) ? -args.a : args.a;
    mit_f64 absB      = (args.b < 0) ? -args.b : args.b;
    mit_f64 maxAbs    = (absA > absB) ? absA : absB;
    mit_f64 relTol    = args.rel * maxAbs;
    mit_f64 tolerance = (relTol > args.abs) ? relTol : args.abs;
    mit_b32 result    = absolute <= tolerance;
    return result;
}

mit_func mit_str
mit_read_entire_file(mit_arena *memory, mit_str filename)
{
    mit_arena tempMem = *memory;

    mit_str result = {0};

    // NOTE(michiel): This fails _hard_ if the name of the file is a directory...
    FILE *f = fopen(filename.buf, "rb");
    if (f)
    {
        fseek(f, 0, SEEK_END);
        result.len = ftell(f);
        fseek(f, 0, SEEK_SET);

        result.buf = (char *)mit_allocate_size(memory, result.len);
        if (result.buf)
        {
            if ((mit_i64)fread(result.buf, 1, result.len, f) == result.len)
            {
                // NOTE(michiel): Fine
            }
            else
            {
                result.len = 0;
            }
        }
        else
        {
            result.len = 0;
        }

        fclose(f);
    }

    if (result.len == 0) {
        while (tempMem.block != memory->block) {
            mit_arena_block *remove = memory->block;
            memory->block = remove->prev;
            free(remove);
        }
        memory->at = tempMem.at;
    }

    return result;
}

#if MI_PLATFORM_LINUX
typedef struct timespec mit_timing;
mit_func void
mit_init_wall_clock(void) {}

mit_func mit_timing
mit_get_wall_clock(void)
{
    mit_timing clock;
    clock_gettime(CLOCK_MONOTONIC, &clock);
    return clock;
}

mit_func mit_f64
mit_get_seconds_elapsed(mit_timing start, mit_timing end)
{
    return ((mit_f64)(end.tv_sec - start.tv_sec)
            + ((mit_f64)(end.tv_nsec - start.tv_nsec) * 1.0e-9));
}

#elif MI_PLATFORM_WIN32
mit_glbl mit_i64 gPerfCountFrequency = 0;
typedef LARGE_INTEGER mit_timing;
mit_func void
mit_init_wall_clock(void)
{
    LARGE_INTEGER perfCountFreqResult;
    QueryPerformanceFrequency(&perfCountFreqResult);
    gPerfCountFrequency = perfCountFreqResult.QuadPart;
    if (gPerfCountFrequency == 0) { gPerfCountFrequency = 1; }
}

mit_func mit_timing
mit_get_wall_clock(void)
{
    mit_timing result;
    QueryPerformanceCounter(&result);
    return result;
}

mit_func mit_f64
mit_get_seconds_elapsed(mit_timing start, mit_timing end)
{
    mit_f64 result = ((mit_f64)(end.QuadPart - start.QuadPart) /
                      (mit_f64)gPerfCountFrequency);
    return result;
}

#elif MI_PLATFORM_APPLE

typedef mit_u64 mit_timing;
mit_func void
mit_init_wall_clock(void) {}

mit_func mit_timing
mit_get_wall_clock(void)
{
    mit_timing clockInNsec = clock_gettime_nsec_np(CLOCK_MONOTONIC_RAW);
    return clockInNsec;
}

mit_func mit_f64
mit_get_seconds_elapsed(mit_timing start, mit_timing end)
{
    return (mit_f64)(end - start) * 1.0e-9;
}

#endif

mit_func void
test_global_abort(void)
{
#if MI_PLATFORM_WIN32
    ExitProcess(1);
#else
    exit(1);
#endif
}

mit_func void
test_exit_program(mit_i32 status)
{
    // NOTE(michiel): Let the test handle it if needed by using the test_assert_abort
    abort();
}

//
// NOTE(michiel): Printing
//

mit_glbl mit_u32 gMitIndent;

mit_func void
mit_increment_print_indent(void)
{
    if (gMitIndent < MIT_U32_MAX) {
        //++gMitIndent;
    }
}

mit_func void
mit_decrement_print_indent(void)
{
    if (gMitIndent > 0) {
        //--gMitIndent;
    }
}

mit_func void
test_print_arg_list(char *format, va_list args)
{
    vfprintf(stdout, format, args);
    fflush(stdout);
}

mit_func void
test_print_line_begin_arg_list(char *format, va_list args)
{
    for (mit_u32 indent = 0; indent < gMitIndent; ++indent) {
        fprintf(stdout, "    ");
    }
    test_print_arg_list(format, args);
}

mit_func void
test_print_line_end_arg_list(char *format, va_list args)
{
    test_print_arg_list(format, args);
    fprintf(stdout, "\n");
}

mit_func void
test_print_line_arg_list(char *format, va_list args)
{
    test_print_line_begin_arg_list(format, args);
    fprintf(stdout, "\n");
}

mit_func void
test_print(char *format, ...)
{
    va_list args;
    va_start(args, format);
    test_print_arg_list(format, args);
    va_end(args);
}

mit_func void
test_print_line_begin(char *format, ...)
{
    va_list args;
    va_start(args, format);
    test_print_line_begin_arg_list(format, args);
    va_end(args);
}

mit_func void
test_print_line_end(char *format, ...)
{
    va_list args;
    va_start(args, format);
    test_print_line_end_arg_list(format, args);
    va_end(args);
}

mit_func void
test_print_line(char *format, ...)
{
    va_list args;
    va_start(args, format);
    test_print_line_arg_list(format, args);
    va_end(args);
}


//
// NOTE(michiel): Test runners
//

#if MI_COMPILER_MSVC
mit_func void
signal_handler(mit_i32 signalNum)
{
    if (gMitContext->expectFail) {
        siglongjmp(gMitContext->failContext, signalNum);
    } else {
        siglongjmp(gMitContext->runContext, signalNum);
    }
}

mit_func LONG WINAPI
structured_exception_handler(PEXCEPTION_POINTERS exceptionPtrs)
{
    PEXCEPTION_RECORD exceptRecord = exceptionPtrs->ExceptionRecord;
    mit_i32 signalNum = 1;
    switch (exceptRecord->ExceptionCode)
    {
        case EXCEPTION_ACCESS_VIOLATION:
        case EXCEPTION_IN_PAGE_ERROR: { signalNum = SIGSEGV; } break;
        //case EXCEPTION_BREAKPOINT:
        //case EXCEPTION_SINGLE_STEP: { signalNum = SIGTRAP; } break;
        case EXCEPTION_FLT_DENORMAL_OPERAND:
        case EXCEPTION_FLT_DIVIDE_BY_ZERO:
        case EXCEPTION_FLT_INEXACT_RESULT:
        case EXCEPTION_FLT_INVALID_OPERATION:
        case EXCEPTION_FLT_OVERFLOW:
        case EXCEPTION_FLT_STACK_CHECK:
        case EXCEPTION_FLT_UNDERFLOW:
        case EXCEPTION_INT_DIVIDE_BY_ZERO:
        case EXCEPTION_INT_OVERFLOW: { signalNum = SIGFPE; } break;
        case EXCEPTION_ILLEGAL_INSTRUCTION: { signalNum = SIGILL; } break;
        //case EXCEPTION_DATATYPE_MISALIGNMENT: { signalNum = SIGBUS: } break;
        default: {} break;
    }
    if (gMitContext->expectFail) {
        siglongjmp(gMitContext->failContext, signalNum);
    } else {
        siglongjmp(gMitContext->runContext, signalNum);
    }
}
#else
mit_func void
signal_handler(mit_i32 signalNum, siginfo_t *signalInfo, void *context)
{
    if (gMitContext->expectFail) {
        siglongjmp(gMitContext->failContext, signalNum);
    } else {
        siglongjmp(gMitContext->runContext, signalNum);
    }
}
#endif

mit_func mit_u32 find_or_create_suite_index(mit_str suiteName)
{
    mit_u32 suiteIndex = MIT_U32_MAX;
    for (mit_u32 index = 0; index < gMitContext->suiteCount; ++index) {
        mit_suite *suite = gMitContext->suites + index;
        if (mit_str_equal(suiteName, suite->name)) {
            suiteIndex = index;
        }
    }

    if (suiteIndex == MIT_U32_MAX) {
        if (gMitContext->suiteCount >= gMitContext->maxSuiteCount) {
            if (gMitContext->maxSuiteCount == 0) { gMitContext->maxSuiteCount = MI_TEST_SUITES_INIT; }
            else                                  { gMitContext->maxSuiteCount = 2 * gMitContext->maxSuiteCount; }
            mit_suite *newSuites = (mit_suite *)mit_allocate_size(&gMitContext->allRunsMemory, gMitContext->maxSuiteCount * sizeof(mit_suite));
            mit_copy_arr(gMitContext->suiteCount, gMitContext->suites, newSuites);
            gMitContext->suites = newSuites;
        }

        suiteIndex = gMitContext->suiteCount;
        mit_suite *suite = gMitContext->suites + gMitContext->suiteCount++;
        suite->name = suiteName;
        suite->runCount = 0;
        suite->failCount = 0;
        suite->maxRunCount = MI_TEST_RUNS_INIT;
        suite->runs = (mit_run *)mit_allocate_size(&gMitContext->allRunsMemory, suite->maxRunCount * sizeof(mit_run));
    }

    return suiteIndex;
}

mit_func mit_run *create_test_run(mit_str suiteName, mit_str runName, mit_test_runner *function)
{
    mit_u32 suiteIndex = find_or_create_suite_index(suiteName);
    mit_suite *suite = gMitContext->suites + suiteIndex;

    if (suite->runCount >= suite->maxRunCount) {
        suite->maxRunCount *= 2;
        mit_run *newRuns = (mit_run *)mit_allocate_size(&gMitContext->allRunsMemory, suite->maxRunCount * sizeof(mit_run));
        mit_copy_arr(suite->runCount, suite->runs, newRuns);
        suite->runs = newRuns;
    }

    mit_run *run = suite->runs + suite->runCount++;
    run->name = runName;
    run->suiteIndex = suiteIndex;
    run->failCount = 0;
    run->f = function;
    return run;
}

mit_func void
test_assertion(mit_b32 asserted, mit_b32 shouldFail, char *file, mit_u32 lineNum, char *format, ...)
{
    gMitContext->expectFail = false;
    if (asserted ^ shouldFail)
    {
        test_print(".");
    }
    else
    {
        test_print_line_end("x");
        char *fileStrip = file;
        char *f = file;
        while (f && *f) {
#if MI_PLATFORM_WIN32
            if (*f == '\\')
#else
            if (*f == '/')
#endif
            {
                fileStrip = f + 1;
            }
            ++f;
        }

        mit_run *run = gMitContext->currentRun;
        if (run->suiteIndex < gMitContext->suiteCount)
        {
            mit_suite *suite = gMitContext->suites + run->suiteIndex;
            test_print_line_begin("%.*s::%.*s:%s:%u: Assertion failed: ",
                                  suite->name.len, suite->name.buf, run->name.len, run->name.buf,
                                  fileStrip, lineNum);
            va_list args;
            va_start(args, format);
            test_print_arg_list(format, args);
            va_end(args);
            test_print_line_end("");
            test_print_line_begin("");
        }
        else
        {
            test_print_line("Suite index out of bounds: %u in %u.", run->suiteIndex, gMitContext->suiteCount);
            test_global_abort();
        }

        ++gMitContext->currentRun->failCount;
        siglongjmp(gMitContext->runContext, 1);
    }
}

mit_func void
test_expectation(mit_b32 expected, mit_b32 shouldFail, char *file, mit_u32 lineNum, char *format, ...)
{
    gMitContext->expectFail = false;
    if (expected ^ shouldFail)
    {
        test_print(".");
    }
    else
    {
        test_print_line_end("x");
        char *fileStrip = file;
        char *f = file;
        while (f && *f) {
#if MI_PLATFORM_WIN32
            if (*f == '\\')
#else
            if (*f == '/')
#endif
            {
                fileStrip = f + 1;
            }
            ++f;
        }

        mit_run *run = gMitContext->currentRun;
        if (run->suiteIndex < gMitContext->suiteCount)
        {
            mit_suite *suite = gMitContext->suites + run->suiteIndex;
            test_print_line_begin("%.*s::%.*s:%s:%u: Expectation failed: ",
                                  suite->name.len, suite->name.buf, run->name.len, run->name.buf,
                                  fileStrip, lineNum);
            va_list args;
            va_start(args, format);
            test_print_arg_list(format, args);
            va_end(args);
            test_print_line_end("");
            test_print_line_begin("");
        }
        else
        {
            test_print_line("Suite index out of bounds: %u in %u.", run->suiteIndex, gMitContext->suiteCount);
            test_global_abort();
        }

        ++gMitContext->currentRun->failCount;
    }
}

mit_func void
test_auto_run(mit_suite *suite, mit_run *run)
{
    gMitContext->currentRun = run;

    if (sigsetjmp(gMitContext->runContext, 1) == 0)
    {
        run->failCount = 0;
        run->f(&gMitContext->runMemory);
        if (run->failCount > 0) {
            ++suite->failCount;
            test_print_line_end("X");
            test_print_line("%.*s failed %u expectation%s", run->name.len, run->name.buf,
                            run->failCount, run->failCount == 1 ? "" : "s");
            test_print_line_begin("");
        } else {
            test_print(".");
        }
    }
    else
    {
        ++suite->failCount;
        test_print_line_end("");
        test_print_line("%.*s completely failed!", run->name.len, run->name.buf);
        test_print_line_begin("");
    }
    mit_clear_arena(&gMitContext->runMemory);
}

mit_func void
test_run_suite(mit_suite *suite)
{
    test_print_line("=========BEGIN=%.*s=================", suite->name.len, suite->name.buf);
    mit_increment_print_indent();
    test_print_line_begin("");

    for (mit_u32 runIndex = 0; runIndex < suite->runCount; ++runIndex)
    {
        mit_run *run = suite->runs + runIndex;
        test_auto_run(suite, run);
    }

    mit_decrement_print_indent();
    test_print_line_end("");
    test_print_line("=========END===%.*s=================", suite->name.len, suite->name.buf);
    test_print_line("");
    if (suite->failCount)
    {
        test_print_line("Test Suite '%.*s' completed, %u fail%s out of %u run%s.", suite->name.len, suite->name.buf,
                        suite->failCount, suite->failCount == 1 ? "" : "s",
                        suite->runCount, suite->runCount == 1 ? "" : "s");
    }
    else
    {
        test_print_line("Test Suite '%.*s' completed, ran %u test%s.", suite->name.len, suite->name.buf,
                        suite->runCount, suite->runCount == 1 ? "" : "s");
    }
    test_print_line("");
}

mit_func mit_i32
test_run_main(mit_i32 argc, char **argv)
{
    mit_init_wall_clock();

    gMitContext->currentRun = 0;
    gMitContext->expectFail = false;

#if MI_PLATFORM_WIN32
    SetUnhandledExceptionFilter(structured_exception_handler);

    if (signal(SIGILL, signal_handler) == SIG_ERR) {
        fprintf(stderr, "Can't handle illegal instructions\n");
    }
    if (signal(SIGABRT, signal_handler) == SIG_ERR) {
        fprintf(stderr, "Can't handle abort instructions\n");
    }
    if (signal(SIGFPE, signal_handler) == SIG_ERR) {
        fprintf(stderr, "Can't handle floating point errors\n");
    }
    if (signal(SIGSEGV, signal_handler) == SIG_ERR) {
        fprintf(stderr, "Can't handle segmentation faults\n");
    }
#else
    struct sigaction newAction = {0};
    newAction.sa_sigaction = signal_handler;
    sigemptyset(&newAction.sa_mask);
    sigaddset(&newAction.sa_mask, SIGILL);
    sigaddset(&newAction.sa_mask, SIGTRAP);
    sigaddset(&newAction.sa_mask, SIGABRT);
    sigaddset(&newAction.sa_mask, SIGFPE);
    sigaddset(&newAction.sa_mask, SIGSEGV);
    // TODO(michiel): SIGBUS for misaligned memory e.d.
    newAction.sa_flags = SA_SIGINFO;

    if (sigaction(SIGILL, &newAction, 0) != 0) {
        fprintf(stderr, "Can't handle illegal instructions\n");
    }
    if (sigaction(SIGTRAP, &newAction, 0) != 0) {
        fprintf(stderr, "Can't handle trap instructions\n");
    }
    if (sigaction(SIGABRT, &newAction, 0) != 0) {
        fprintf(stderr, "Can't handle abort instructions\n");
    }
    if (sigaction(SIGFPE, &newAction, 0) != 0) {
        fprintf(stderr, "Can't handle floating point errors\n");
    }
    if (sigaction(SIGSEGV, &newAction, 0) != 0) {
        fprintf(stderr, "Can't handle segmentation faults\n");
    }
#endif

    mit_i32 result = 0;

    mit_b32 printHelp = false;
    mit_suite *runSuite = 0;
    mit_run *runTest = 0;
    for (mit_i32 idx = 1; idx < argc; ++idx) {
        mit_str arg = mit_cstr(argv[idx]);
        if (mit_str_equal(arg, mit_cstr("--help")) || mit_str_equal(arg, mit_cstr("-h"))) {
            printHelp = true;
            result = 0;
        }
        else if (mit_str_equal(arg, mit_cstr("--suite")) || mit_str_equal(arg, mit_cstr("-s"))) {
            ++idx;
            if (idx < argc) {
                mit_str suiteName = mit_cstr(argv[idx]);
                for (mit_u32 suiteIdx = 0; suiteIdx < gMitContext->suiteCount; ++suiteIdx) {
                    mit_suite *suite = gMitContext->suites + suiteIdx;
                    if (mit_str_equal(suiteName, suite->name)) {
                        runSuite = suite;
                        break;
                    }
                }
                if (runSuite == 0) {
                    test_print_line("Suite %.*s not found!", suiteName.len, suiteName.buf);
                    result = 1;
                }
            } else {
                test_print_line("No suite name supplied!");
                printHelp = true;
                result = 1;
            }
        }
        else if (mit_str_equal(arg, mit_cstr("--run")) || mit_str_equal(arg, mit_cstr("-r"))) {
            ++idx;
            if ((idx + 1) < argc) {
                mit_str suiteName = mit_cstr(argv[idx++]);
                mit_str runName = mit_cstr(argv[idx]);
                for (mit_u32 suiteIdx = 0; suiteIdx < gMitContext->suiteCount; ++suiteIdx) {
                    mit_suite *suite = gMitContext->suites + suiteIdx;
                    if (mit_str_equal(suiteName, suite->name)) {
                        for (mit_u32 runIdx = 0; runIdx < suite->runCount; ++runIdx) {
                            mit_run *run = suite->runs + runIdx;
                            if (mit_str_equal(runName, run->name)) {
                                runTest = run;
                                runSuite = suite;
                                break;
                            }
                        }
                        break;
                    }
                }
                if (runTest == 0) {
                    test_print_line("Test %.*s not found in suite %.*s!", runName.len, runName.buf, suiteName.len, suiteName.buf);
                    result = 1;
                }
            } else if (idx < argc) {
                test_print_line("No run name supplied!");
                printHelp = true;
                result = 1;
            } else {
                test_print_line("No suite or run name supplied!");
                printHelp = true;
                result = 1;
            }
        }
    }

    if (printHelp || (result != 0))
    {
        if (printHelp) {
            test_print_line("Usage: %s [OPTION]", argv[0]);
            test_print_line("Runs test suites in batches and reports any asserts to the user.");
            test_print_line("");
            test_print_line("Options:");
            test_print_line("  -s, --suite NAME         run only the NAME suite");
            test_print_line("  -r, --run SUITE TEST     run only TEST in SUITE");
            test_print_line("  -h, --help               print this help and exit");
        }
    }
    else if (runTest && runSuite)
    {
        test_auto_run(runSuite, runTest);
        test_print_line("");
        test_print_line("====Test Summary==============");
        test_print_line("Test %.*s::%.*s %s.", runSuite->name.len, runSuite->name.buf,
                        runTest->name.len, runTest->name.buf,
                        runSuite->failCount ? "failed" : "completed");
        test_print_line("");
        result = runSuite->failCount;
    }
    else if (runSuite)
    {
        test_run_suite(runSuite);

        mit_u32 fails = runSuite->failCount;
        mit_u32 runs = runSuite->runCount;
        test_print_line("");
        test_print_line("====Test Summary==============");
        test_print_line("Ran a total of %u test%s.", runs, runs == 1 ? "" : "s");
        test_print_line("Of %s %u run%s %u test%s failed.", runs == 1 ? "this" : "these",
                        runs, runs == 1 ? "" : "s", fails, fails == 1 ? "" : "s");
        test_print_line("");
        result = fails;
    }
    else
    {
        for (mit_u32 suiteIndex = 0; suiteIndex < gMitContext->suiteCount; ++suiteIndex)
        {
            mit_suite *suite = gMitContext->suites + suiteIndex;
            test_run_suite(suite);
        }

        if (gMitContext->suiteCount)
        {
            test_print_line("");
            test_print_line("====Test Summary==============");
            test_print_line("Ran a total of %u suite%s.", gMitContext->suiteCount, gMitContext->suiteCount == 1 ? "" : "s");
            mit_u32 fails = 0;
            mit_u32 runs = 0;
            for (mit_u32 suiteIdx = 0; suiteIdx < gMitContext->suiteCount; ++suiteIdx)
            {
                mit_suite *suite = gMitContext->suites + suiteIdx;
                fails += suite->failCount;
                runs += suite->runCount;
            }
            test_print_line("Ran a total of %u test%s.", runs, runs == 1 ? "" : "s");
            test_print_line("Of %s %u run%s %u test%s failed.", runs == 1 ? "this" : "these",
                            runs, runs == 1 ? "" : "s", fails, fails == 1 ? "" : "s");
            test_print_line("");
            result = fails;
        }
        else
        {
            test_print_line("No test suites ran.");
            result = 1;
        }
    }

    return result;
}
