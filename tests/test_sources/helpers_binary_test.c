#include "tests.h"

// int get_bit(const s21_decimal *value, int index_bit);
START_TEST(test_get_bit_normal_one) {
  s21_decimal decimal = {.bits[0] = 16};
  ck_assert_int_eq(get_bit(&decimal, 4), 1);
}
END_TEST

START_TEST(test_get_bit_normal_zero) {
  s21_decimal decimal = {.bits[0] = 16};
  ck_assert_int_eq(get_bit(&decimal, 10), 0);
}
END_TEST

START_TEST(test_get_bit_out_of_range) {
  s21_decimal decimal = {.bits[0] = 16};
  ck_assert_int_eq(get_bit(&decimal, 178), -1);
}
END_TEST

// void set_bit(s21_decimal *value, int bit_value, int index_bit);
START_TEST(test_set_bit_normal_one) {
  s21_decimal decimal = {};
  set_bit(&decimal, 1, 4);
  ck_assert_int_eq(decimal.bits[0], 16);
}
END_TEST

START_TEST(test_set_bit_normal_zero) {
  s21_decimal decimal = {.bits[0] = -1};
  set_bit(&decimal, 0, 4);
  ck_assert_int_eq(decimal.bits[0], -1 - 16);
}
END_TEST

START_TEST(test_set_bit_out_of_range) {
  s21_decimal decimal = {};
  set_bit(&decimal, 1, 178);
  int test_result = decimal.bits[0] == 0 &&
                    decimal.bits[1] == 0 &&
                    decimal.bits[2] == 0 &&
                    decimal.bits[3] == 0;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

// int get_sign(s21_decimal *value);
START_TEST(test_get_sign) {
  s21_decimal decimal = {.bits[3] = (int)0b10000000000000000000000000000000};
  ck_assert_int_eq(get_sign(&decimal), 1);
}
END_TEST

// void set_sign(s21_decimal *value, int sign_value);
START_TEST(test_set_sign) {
  s21_decimal decimal = {};
  set_sign(&decimal, 1);
  ck_assert_int_eq(decimal.bits[3], (int)0b10000000000000000000000000000000);
}
END_TEST

// int get_pow(s21_decimal *value);
START_TEST(test_get_pow) {
  s21_decimal decimal = {.bits[3] = (int)0b00000000000001100000000000000000};
  ck_assert_int_eq(get_pow(&decimal), 6);
}
END_TEST

// void set_pow(s21_decimal *value, int pow_value);
START_TEST(test_set_pow_normal) {
  s21_decimal decimal = {};
  set_pow(&decimal, 6);
  ck_assert_int_eq(decimal.bits[3], (int)0b00000000000001100000000000000000);
}
END_TEST

START_TEST(test_set_pow_out_of_range_value) {
  s21_decimal decimal = {};
  set_pow(&decimal, 30);
  ck_assert_int_eq(decimal.bits[3], 0);
}
END_TEST

// void set_all_bits(s21_decimal *value, int bits_value);
START_TEST(test_set_all_bits) {
  s21_decimal decimal = {};
  set_all_bits(&decimal, 1);
  int test_result = decimal.bits[0] == -1 &&
                    decimal.bits[1] == -1 &&
                    decimal.bits[2] == -1 &&
                    decimal.bits[3] == 0;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

// void invert_bits(s21_decimal *value, int highest_index);
START_TEST(test_invert_bits_normal) {
  s21_decimal decimal = {};
  decimal.bits[0] = -1;
  decimal.bits[1] = -1;
  decimal.bits[2] = -1;
  invert_bits(&decimal, 63);
  int test_result = decimal.bits[0] == 0 &&
                    decimal.bits[1] == 0 &&
                    decimal.bits[2] == -1 &&
                    decimal.bits[3] == 0;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

START_TEST(test_invert_bits_out_of_range) {
  s21_decimal decimal = {};
  decimal.bits[0] = -1;
  decimal.bits[1] = -1;
  decimal.bits[2] = -1;
  invert_bits(&decimal, 100);
  int test_result = decimal.bits[0] == -1 &&
                    decimal.bits[1] == -1 &&
                    decimal.bits[2] == -1 &&
                    decimal.bits[3] == 0;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

// void s21_decimal_shift_right(s21_decimal *value, int shift);
START_TEST(test_s21_decimal_shift_right_normal) {
  s21_decimal decimal = {};
  decimal.bits[0] = (int)0b00000000000000010001000000000001;
  decimal.bits[1] = (int)0b00000000000000000000000011000000;
  decimal.bits[2] = (int)0b10000000000000000000000000000001;
  s21_decimal_shift_right(&decimal, 3);
  int test_result = decimal.bits[0] == (int)0b00000000000000000010001000000000 &&
                    decimal.bits[1] == (int)0b00100000000000000000000000011000 &&
                    decimal.bits[2] == (int)0b00010000000000000000000000000000 &&
                    decimal.bits[3] == 0;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

START_TEST(test_s21_decimal_shift_right_value_size) {
  s21_decimal decimal = {};
  decimal.bits[0] = -1;
  decimal.bits[1] = -1;
  decimal.bits[2] = -1;
  s21_decimal_shift_right(&decimal, 96);
  int test_result = decimal.bits[0] == 0 &&
                    decimal.bits[1] == 0 &&
                    decimal.bits[2] == 0 &&
                    decimal.bits[3] == 0;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

// void s21_decimal_shift_left(s21_decimal *value, int shift);
START_TEST(test_s21_decimal_shift_left_normal) {
  s21_decimal decimal = {};
  decimal.bits[0] = (int)0b00000000000000000010001000000000;
  decimal.bits[1] = (int)0b00100000000000000000000000011000;
  decimal.bits[2] = (int)0b00010000000000000000000000000000;
  s21_decimal_shift_left(&decimal, 3);
  int test_result = decimal.bits[0] == (int)0b00000000000000010001000000000000 &&
                    decimal.bits[1] == (int)0b00000000000000000000000011000000 &&
                    decimal.bits[2] == (int)0b10000000000000000000000000000001 &&
                    decimal.bits[3] == 0;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

START_TEST(test_s21_decimal_shift_left_value_size) {
  s21_decimal decimal = {};
  decimal.bits[0] = -1;
  decimal.bits[1] = -1;
  decimal.bits[2] = -1;
  s21_decimal_shift_left(&decimal, 96);
  int test_result = decimal.bits[0] == 0 &&
                    decimal.bits[1] == 0 &&
                    decimal.bits[2] == 0 &&
                    decimal.bits[3] == 0;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

TCase *create_s21_binary_tcase(void) {
  TCase *tc_binary = tcase_create("s21_binary_test");

  // int get_bit(const s21_decimal *value, int index_bit);
  tcase_add_test(tc_binary, test_get_bit_normal_one);
  tcase_add_test(tc_binary, test_get_bit_normal_zero);
  tcase_add_test(tc_binary, test_get_bit_out_of_range);

  // void set_bit(s21_decimal *value, int bit_value, int index_bit);
  tcase_add_test(tc_binary, test_set_bit_normal_one);
  tcase_add_test(tc_binary, test_set_bit_normal_zero);
  tcase_add_test(tc_binary, test_set_bit_out_of_range);

  // int get_sign(s21_decimal *value);
  tcase_add_test(tc_binary, test_get_sign);

  // void set_sign(s21_decimal *value, int sign_value);
  tcase_add_test(tc_binary, test_set_sign);

  // int get_pow(s21_decimal *value);
  tcase_add_test(tc_binary, test_get_pow);

  // void set_pow(s21_decimal *value, int pow_value);
  tcase_add_test(tc_binary, test_set_pow_normal);
  tcase_add_test(tc_binary, test_set_pow_out_of_range_value);

  // void set_all_bits(s21_decimal *value, int bits_value);
  tcase_add_test(tc_binary, test_set_all_bits);

  // void invert_bits(s21_decimal *value, int highest_index);
  tcase_add_test(tc_binary, test_invert_bits_normal);
  tcase_add_test(tc_binary, test_invert_bits_out_of_range);

  // void s21_decimal_shift_right(s21_decimal *value, int shift);
  tcase_add_test(tc_binary, test_s21_decimal_shift_right_normal);
  tcase_add_test(tc_binary, test_s21_decimal_shift_right_value_size);

  // void s21_decimal_shift_left(s21_decimal *value, int shift);
  tcase_add_test(tc_binary, test_s21_decimal_shift_left_normal);
  tcase_add_test(tc_binary, test_s21_decimal_shift_left_value_size);
  return tc_binary;
}