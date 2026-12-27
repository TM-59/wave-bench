/* A minimal test harness: CHECK counts and reports failures, RUN runs one test function and
 * CHECK_DONE prints the summary and returns the exit status from main. */
#ifndef CHECK_H
#define CHECK_H

#include <math.h>
#include <stdio.h>

static int checks, failures;

#define CHECK(c)                                                                                   \
    do {                                                                                           \
        checks++;                                                                                  \
        if (!(c)) {                                                                                \
            failures++;                                                                            \
            printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #c);                                    \
        }                                                                                          \
    } while (0)

/* |got - want| <= tol * |want|, printing both numbers so the margin is visible in the log. */
#define CHECK_REL(got, want, tol)                                                                  \
    do {                                                                                           \
        double g_ = (got), w_ = (want);                                                            \
        double r_ = fabs(g_ - w_) / fabs(w_);                                                      \
        printf("  %-34s %15.9g vs %15.9g  rel %.2e (tol %.1e)\n", #got, g_, w_, r_, (double)(tol)); \
        CHECK(r_ <= (tol));                                                                        \
    } while (0)

/* got <= limit, for errors and drifts that should be small; both numbers are printed. */
#define CHECK_LE(got, limit)                                                                       \
    do {                                                                                           \
        double g_ = (got), l_ = (limit);                                                           \
        printf("  %-46s %.3e <= %.3e\n", #got, g_, l_);                                            \
        CHECK(g_ <= l_);                                                                           \
    } while (0)

#define RUN(test)                                                                                  \
    do {                                                                                           \
        printf("%s\n", #test);                                                                     \
        test();                                                                                    \
    } while (0)

#define CHECK_DONE()                                                                               \
    do {                                                                                           \
        printf("%d checks, %d failures\n", checks, failures);                                      \
        return failures ? 1 : 0;                                                                   \
    } while (0)

#endif
