#include <unity.h>
#include <math.h>
#include <common/epoch_time.h>

void setUp(void) {
}
void tearDown(void) {
}

/* 2020-01-01 UTC */
#define SECONDS_2020 1577836800LL
/* 2100-01-01 UTC */
#define SECONDS_2100 4102444800LL

void test_epoch_seconds_range(void) {
    long long s = epoch_seconds();
    TEST_ASSERT(s > SECONDS_2020);
    TEST_ASSERT(s < SECONDS_2100);
}

void test_epoch_millis_consistency(void) {
    long long s = epoch_seconds();
    long long m = epoch_millis();

    /* millis must be within 1 second of seconds * 1000 */
    TEST_ASSERT(m >= s * 1000LL - 1000LL);
    TEST_ASSERT(m <= s * 1000LL + 1000LL);

    /* sub-second remainder is in [0, 1000) */
    TEST_ASSERT(m % 1000LL >= 0);
    TEST_ASSERT(m % 1000LL < 1000LL);
}

void test_epoch_nanos_consistency(void) {
    long long m = epoch_millis();
    long long n = epoch_nanos();

    /* nanos must be within 1 millisecond (1e6 ns) of millis * 1e6 */
    TEST_ASSERT(n >= m * 1000000LL - 1000000LL);
    TEST_ASSERT(n <= m * 1000000LL + 1000000LL);

    /* sub-millisecond remainder is in [0, 1e6) */
    TEST_ASSERT(n % 1000000LL >= 0);
    TEST_ASSERT(n % 1000000LL < 1000000LL);
}

void test_epoch_nanos_range(void) {
    long long n = epoch_nanos();
    long long s = (long long)n / SEC_AS_NSEC;
    TEST_ASSERT(s > SECONDS_2020);
    TEST_ASSERT(s < SECONDS_2100);
}

void test_epoch_monotonic(void) {
    long long m1 = epoch_millis();
    long long m2 = epoch_millis();
    TEST_ASSERT(m2 >= m1);

    long long n1 = epoch_nanos();
    long long n2 = epoch_nanos();
    TEST_ASSERT(n2 >= n1);
}

void test_timesec_diff_zero(void) {
    struct timesec t = { 12345, 678901234 };
    TEST_ASSERT_TRUE(fabs(timesec_diff(t, t) - 0.0) < 1e-12);
}

void test_timesec_diff_same_second(void) {
    struct timesec start = { 1000, 100000000LL };
    struct timesec end   = { 1000, 900000000LL };
    /* 0.8 s */
    TEST_ASSERT_TRUE(fabs(timesec_diff(start, end) - 0.8) < 1e-9);
}

void test_timesec_diff_simple_seconds(void) {
    struct timesec start = { 1000, 0 };
    struct timesec end   = { 1005, 201700000LL };
    /* 5.2017 s */
    TEST_ASSERT_TRUE(fabs(timesec_diff(start, end) - 5.2017) < 1e-9);
}

void test_timesec_diff_nanos_wrap(void) {
    struct timesec start = { 1, 900000000LL };
    struct timesec end   = { 2, 100000000LL };
    /* end - start = 1s + (100000000 - 900000000)ns = 0.2 s */
    TEST_ASSERT_TRUE(fabs(timesec_diff(start, end) - 0.2) < 1e-9);
}

int main(void) {
    UNITY_BEGIN();

    RUN_TEST(test_epoch_seconds_range);
    RUN_TEST(test_epoch_millis_consistency);
    RUN_TEST(test_epoch_nanos_consistency);
    RUN_TEST(test_epoch_nanos_range);
    RUN_TEST(test_epoch_monotonic);
    RUN_TEST(test_timesec_diff_zero);
    RUN_TEST(test_timesec_diff_same_second);
    RUN_TEST(test_timesec_diff_simple_seconds);
    RUN_TEST(test_timesec_diff_nanos_wrap);

    return UNITY_END();
}
