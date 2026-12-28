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

int main() {  // the program starts here
  UNITY_BEGIN();  // start the test run
  RUN_TEST(test_right_of_line); 
  RUN_TEST(test_left_of_line);
  RUN_TEST(test_on_line);
  return UNITY_END();  // print the results and report pass or fail
}  // end 