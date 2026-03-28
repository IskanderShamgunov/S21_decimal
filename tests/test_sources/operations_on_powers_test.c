#include "tests.h"

// void normalize_pow(s21_decimal *value_1, s21_decimal *value_2, int forced);
START_TEST(test_normalize_pow_not_forced_normalizable) {
  s21_decimal decimal_1 = {};
  decimal_1.bits[2] = 15 << 16;
  decimal_1.bits[3] = 10 << 16;
  s21_decimal decimal_2 = {};
  decimal_2.bits[1] = 43 << 8;
  decimal_2.bits[3] = 5 << 16;
  normalize_pow(&decimal_1, &decimal_2, 0);
  int decimal_1_normalized = decimal_1.bits[0] == 0 &&
                             decimal_1.bits[1] == 0 &&
                             decimal_1.bits[2] == (int)0b00000000000000011000000000000000 &&
                             decimal_1.bits[3] == 9 << 16;
  int decimal_2_normalized = decimal_2.bits[0] == 0 &&
                             decimal_2.bits[1] == (int)0b00000110100011111011000000000000 &&
                             decimal_2.bits[2] == 0 &&
                             decimal_2.bits[3] == 9 << 16;
  int test_result = decimal_1_normalized && decimal_2_normalized;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

START_TEST(test_normalize_pow_not_forced_not_normalizable) {
  s21_decimal decimal_1 = {};
  decimal_1.bits[2] = 15 << 16;
  decimal_1.bits[3] = 28 << 16;
  s21_decimal decimal_2 = {};
  decimal_2.bits[1] = 43 << 8;
  decimal_2.bits[3] = 5 << 16;
  normalize_pow(&decimal_1, &decimal_2, 0);
  int decimal_1_normalized = decimal_1.bits[0] == 0 &&
                             decimal_1.bits[1] == 0 &&
                             decimal_1.bits[2] == (int)0b00000000000000011000000000000000 &&
                             decimal_1.bits[3] == 27 << 16;
  int decimal_2_normalized = decimal_2.bits[0] == 0 &&
                             decimal_2.bits[1] == (int)0b01010111100000000000000000000000 &&
                             decimal_2.bits[2] == (int)0b10011000110001000100010110101101 &&
                             decimal_2.bits[3] == 20 << 16;
  int test_result = decimal_1_normalized && decimal_2_normalized;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

START_TEST(test_normalize_pow_forced) {
  s21_decimal decimal_1 = {};
  decimal_1.bits[2] = 15 << 16;
  decimal_1.bits[3] = 28 << 16;
  s21_decimal decimal_2 = {};
  decimal_2.bits[1] = 43 << 8;
  decimal_2.bits[3] = 5 << 16;
  normalize_pow(&decimal_1, &decimal_2, 1);
  int decimal_1_normalized = decimal_1.bits[0] == (int)0b10000001101100000110111011001000 &&
                             decimal_1.bits[1] == (int)0b00000010100001000011111010111110 &&
                             decimal_1.bits[2] == 0 &&
                             decimal_1.bits[3] == 20 << 16;
  int decimal_2_normalized = decimal_2.bits[0] == 0 &&
                             decimal_2.bits[1] == (int)0b01010111100000000000000000000000 &&
                             decimal_2.bits[2] == (int)0b10011000110001000100010110101101 &&
                             decimal_2.bits[3] == 20 << 16;
  int test_result = decimal_1_normalized && decimal_2_normalized;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

// int get_remainder(s21_decimal value, int divider);
START_TEST(test_get_remainder) {
  s21_decimal decimal = {};
  decimal.bits[0] = 1232654;
  ck_assert_int_eq(get_remainder(decimal, 10), 4);
}
END_TEST

// void increase_pow(s21_decimal *value, int scale);
START_TEST(test_increase_pow_normal) {
  s21_decimal decimal = {};
  decimal.bits[1] = 43 << 8;
  decimal.bits[3] = 5 << 16;
  increase_pow(&decimal, 15);
  int test_result = decimal.bits[0] == 0 &&
                    decimal.bits[1] == (int)0b01010111100000000000000000000000 &&
                    decimal.bits[2] == (int)0b10011000110001000100010110101101 &&
                    decimal.bits[3] == 20 << 16;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

START_TEST(test_increase_pow_out_of_range) {
  s21_decimal decimal = {};
  decimal.bits[1] = 43 << 8;
  decimal.bits[3] = 13 << 16;
  increase_pow(&decimal, 300);
  int test_result = decimal.bits[0] == 0 &&
                    decimal.bits[1] == (int)0b01010111100000000000000000000000 &&
                    decimal.bits[2] == (int)0b10011000110001000100010110101101 &&
                    decimal.bits[3] == 28 << 16;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

// void decrease_pow(s21_decimal *value, int scale, int forced);
START_TEST(test_decrease_pow_normal_not_forced) {
  s21_decimal decimal = {};
  decimal.bits[2] = 15 << 16;
  decimal.bits[3] = 10 << 16;
  decrease_pow(&decimal, 10, 0);
  int test_result = decimal.bits[0] == 0 &&
                             decimal.bits[1] == 0 &&
                             decimal.bits[2] == (int)0b00000000000000011000000000000000 &&
                             decimal.bits[3] == 9 << 16;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

START_TEST(test_decrease_pow_normal_forced) {
  s21_decimal decimal = {};
  decimal.bits[2] = 15 << 16;
  decimal.bits[3] = 10 << 16;
  decrease_pow(&decimal, 3, 1);
  int test_result = decimal.bits[0] == (int)0b11010111000010100011110101110001 &&
                    decimal.bits[1] == (int)0b00001010001111010111000010100011 &&
                    decimal.bits[2] == (int)0b00000000000000000000001111010111 &&
                    decimal.bits[3] == 7 << 16;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

START_TEST(test_decrease_pow_out_of_range_forced) {
  s21_decimal decimal = {};
  decimal.bits[2] = 15 << 16;
  decimal.bits[3] = 10 << 16;
  decrease_pow(&decimal, 15, 1);
  int test_result = decimal.bits[0] == (int)0b01110111000011101001000001111000 &&
                    decimal.bits[1] == (int)0b00000000000001100111000101000100 &&
                    decimal.bits[2] == 0 &&
                    decimal.bits[3] == 0;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

TCase *create_s21_operations_on_powers_tcase(void) {
  TCase *tc_powers = tcase_create("s21_operations_on_powers_test");

  // void normalize_pow(s21_decimal *value_1, s21_decimal *value_2, int forced);
  tcase_add_test(tc_powers, test_normalize_pow_not_forced_normalizable);
  tcase_add_test(tc_powers, test_normalize_pow_not_forced_not_normalizable);
  tcase_add_test(tc_powers, test_normalize_pow_forced);

  // int get_remainder(s21_decimal value, int divider);
  tcase_add_test(tc_powers, test_get_remainder);
  
  // void increase_pow(s21_decimal *value, int scale);
  tcase_add_test(tc_powers, test_increase_pow_normal);
  tcase_add_test(tc_powers, test_increase_pow_out_of_range);
  
  // void decrease_pow(s21_decimal *value, int scale, int forced);
  tcase_add_test(tc_powers, test_decrease_pow_normal_not_forced);
  tcase_add_test(tc_powers, test_decrease_pow_normal_forced);
  tcase_add_test(tc_powers, test_decrease_pow_out_of_range_forced);

  return tc_powers;
}