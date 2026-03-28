#include "tests.h"

Suite *s21_decimal_suite(void) {
  Suite *s;

  s = suite_create("s21_decimal");
  suite_add_tcase(s, create_s21_init_tcase());
  suite_add_tcase(s, create_s21_binary_tcase());
  suite_add_tcase(s, create_s21_binary_ext_tcase());
  suite_add_tcase(s, create_s21_checks_tcase());
  suite_add_tcase(s, create_s21_operations_on_powers_tcase());
  suite_add_tcase(s, create_s21_arithmetics_helpers_tcase());
  suite_add_tcase(s, create_s21_add_tcase());
  suite_add_tcase(s, create_s21_sub_tcase());
  suite_add_tcase(s, create_s21_mul_tcase());
  suite_add_tcase(s, create_s21_div_tcase());

  return s;
}

int main(void) {
  int no_failed = 0;
  Suite *s;
  SRunner *runner;
  s = s21_decimal_suite();
  runner = srunner_create(s);
  srunner_set_fork_status(runner, CK_NOFORK);
  srunner_run_all(runner, CK_VERBOSE);
  no_failed = srunner_ntests_failed(runner);
  srunner_free(runner);
  return (no_failed == 0) ? 0 : 1;
}
