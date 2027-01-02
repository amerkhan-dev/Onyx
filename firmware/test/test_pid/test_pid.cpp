#include <unity.h>
#include "pid.h"

void setUp() {}
void tearDown() {}

void test_right_of_line() {
    PID pid(2.0f);
    float output = pid.update(0.0f, 4.0f, 0.01f);
    TEST_ASSERT_FLOAT_WITHIN(0.001f, -8.0f, output);
}

void test_left_of_line() {
    PID pid(2.0f);
    float output = pid.update(0.0f, -4.0f, 0.01f);
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 8.0f, output);
}

void test_on_line() {
  PID pid(2.0f);
  float output = pid.update(0.0f, 0.0f, 0.01f);
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f, output);
}

void test_d_eases_off() {  // checks that D softens the turn
    PID pid(2.0f, 0.1f);  // kp = 2, kd = 0.1
    pid.update(0.0f, 4.0f, 0.1f);  // first look: 4 right
    float output = pid.update(0.0f, 3.0f, 0.1f);  // second look: 3 right
    TEST_ASSERT_FLOAT_WITHIN(0.001f, -5.0f, output);  // expect -5
}  // end of test

void test_zero_dt_skips_d() {  // checks that no time passed means no D
    PID pid(2.0f, 0.1f);  // kp = 2, kd = 0.1
    pid.update(0.0f, 4.0f, 0.1f);  // first look, so there is a last error
    float output = pid.update(0.0f, 3.0f, 0.0f);  // second look, with dt = 0
    TEST_ASSERT_FLOAT_WITHIN(0.001f, -6.0f, output);  // expect only P: 2 * -3
}  // end of test

void test_i_builds_up(void) {  // checks that I remembers error over several looks
    PID pid(0.0f, 0.0f, 1.0f);  // P and D off, I = 1, so the output is just the running total
    pid.update(0.0f, 2.0f, 0.1f);  // look 1: error -2 for 0.1s, total -0.2
    pid.update(0.0f, 2.0f, 0.1f);  // look 2: same error, total -0.4
    float output = pid.update(0.0f, 2.0f, 0.1f);  // look 3: total -0.6, and keep the answer
    TEST_ASSERT_FLOAT_WITHIN(0.001f, -0.6f, output);  // pass if within 0.001 of -0.6, since decimals aren't exact
}  // end of test

int main() {  // the program starts here
  UNITY_BEGIN();  // start the test run
  RUN_TEST(test_right_of_line); 
  RUN_TEST(test_left_of_line);
  RUN_TEST(test_on_line);
  RUN_TEST(test_d_eases_off);
  RUN_TEST(test_zero_dt_skips_d);
  RUN_TEST(test_i_builds_up);  // tell the test runner to run the new test
  return UNITY_END();  // print the results and report pass or fail
}  // end 

