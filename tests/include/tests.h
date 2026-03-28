#ifndef S21_DECIMAL_TEST
#define S21_DECIMAL_TEST

#include <check.h>
#include <limits.h>
#include "s21_decimal.h"

TCase *create_s21_init_tcase(void);
TCase *create_s21_binary_tcase(void);
TCase *create_s21_binary_ext_tcase(void);
TCase *create_s21_checks_tcase(void);
TCase *create_s21_operations_on_powers_tcase(void);
TCase *create_s21_arithmetics_helpers_tcase(void);
TCase *create_s21_add_tcase(void);
TCase *create_s21_sub_tcase(void);
TCase *create_s21_mul_tcase(void);
TCase *create_s21_div_tcase(void);

Suite *s21_decimal_suite(void);


#endif