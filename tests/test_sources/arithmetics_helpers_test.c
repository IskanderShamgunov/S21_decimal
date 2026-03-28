#include "tests.h"

// void s21_add_ext(s21_decimal_ext value_1, s21_decimal_ext value_2, s21_decimal_ext *result);
START_TEST(test_s21_add) {
  s21_decimal_ext decimal_ext_1 = {};
  decimal_ext_1.decimals[0].bits[0] = (int)0b00000000000100101111101011011111;
  decimal_ext_1.decimals[0].bits[1] = (int)0b10101010011010100111010100101010;
  decimal_ext_1.decimals[0].bits[2] = (int)0b11111011010110100011010101110010;
  s21_decimal_ext decimal_ext_2 = {};
  decimal_ext_2.decimals[0].bits[0] = (int)0b01001101011010100001011010000101;
  decimal_ext_2.decimals[0].bits[1] = (int)0b01001100101011100100011110010101;
  decimal_ext_2.decimals[0].bits[2] = (int)0b01001000110011010110101011110011;
  s21_decimal_ext result_ext = {};
  s21_add_ext(decimal_ext_1, decimal_ext_2, &result_ext);
  int test_result = 
  result_ext.decimals[0].bits[0] == (int)0b01001101011111010001000101100100 &&
  result_ext.decimals[0].bits[1] == (int)0b11110111000110001011110010111111 &&
  result_ext.decimals[0].bits[2] == (int)0b01000100001001111010000001100101 &&
  result_ext.decimals[0].bits[3] == (int)0b00000000000000000000000000000001 &&
  result_ext.decimals[1].bits[0] == 0 &&
  result_ext.decimals[1].bits[1] == 0 &&
  result_ext.decimals[1].bits[2] == 0 &&
  result_ext.decimals[1].bits[3] == 0;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

// s21_decimal handle_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
START_TEST(test_handle_div) {
  s21_decimal decimal_1 = {};
  decimal_1.bits[2] = 15 << 16;
  s21_decimal decimal_2 = {};
  decimal_2.bits[1] = 43 << 8;
  s21_decimal result = {};
  s21_decimal remainder = handle_div(decimal_1, decimal_2, &result);
  int result_value =  result.bits[0] == (int)0b01001101011001010011010110010100 &&
                      result.bits[1] == (int)0b00000000000000000000000001011001 &&
                      result.bits[2] == 0 &&
                      result.bits[3] == 0;
  int remainder_value = remainder.bits[0] == 0 &&
                        remainder.bits[1] == (int)0b00000000000000000010010000000000 &&
                        remainder.bits[2] == 0 &&
                        remainder.bits[3] == 0;
  ck_assert_int_eq(result_value && remainder_value, 1);
}
END_TEST

// int s21_decimal_ext_div10(s21_decimal_ext *value)
START_TEST(test_s21_decimal_ext_div10) {
  s21_decimal_ext decimal_ext_1 = {};
  decimal_ext_1.decimals[0].bits[0] = (int)0b00000000000100101111101011011011;
  decimal_ext_1.decimals[0].bits[1] = (int)0b10101010011010100111010100101010;
  decimal_ext_1.decimals[0].bits[2] = (int)0b11111011010110100011010101110010;
  int remainder = s21_decimal_ext_div10(&decimal_ext_1);
  int result_value =
    decimal_ext_1.decimals[0].bits[0] == (int)0b11001100110011101011001010101111 &&
    decimal_ext_1.decimals[0].bits[1] == (int)0b11011101110101110111001000011101 &&
    decimal_ext_1.decimals[0].bits[2] == (int)0b00011001001000101001111011110001 &&
    decimal_ext_1.decimals[0].bits[3] == 0 &&
    decimal_ext_1.decimals[1].bits[0] == 0 &&
    decimal_ext_1.decimals[1].bits[1] == 0 &&
    decimal_ext_1.decimals[1].bits[2] == 0 &&
    decimal_ext_1.decimals[1].bits[3] == 0 &&
    remainder == 5;

  ck_assert_int_eq(result_value, 1);
}
END_TEST

// void handle_mul_ext(s21_decimal_ext value_1_ext, s21_decimal value_2, s21_decimal_ext *result_ext)
START_TEST(test_handle_mul_ext) {
  s21_decimal_ext decimal_ext_1 = {};
  decimal_ext_1.decimals[0].bits[0] = (int)0b00000000000100101111101011011011;
  decimal_ext_1.decimals[0].bits[1] = (int)0b10101010011010100111010100101010;
  decimal_ext_1.decimals[0].bits[2] = (int)0b11111011010110100011010101110010;
  s21_decimal decimal_2 = {};
  decimal_2.bits[0] = (int)0b10101010011010100111010100101010;
  decimal_2.bits[1] = (int)0b10101010101001000011111011101010;
  decimal_2.bits[2] = (int)0b00000000000011110101101001000110;
  s21_decimal_ext result_ext = {};
  handle_mul_ext(decimal_ext_1, decimal_2, &result_ext);

  int result_value =
    result_ext.decimals[0].bits[0] == (int)0b11111100011100010011111011101110 &&
    result_ext.decimals[0].bits[1] == (int)0b11010000110110100110001110001011 &&
    result_ext.decimals[0].bits[2] == (int)0b10100010101110011110111110011101 &&
    result_ext.decimals[0].bits[3] == (int)0b10000111000110111011101010010111 &&
    result_ext.decimals[1].bits[0] == (int)0b00111010101110000001010010001111 &&
    result_ext.decimals[1].bits[1] == (int)0b00000000000011110001001011101100 &&
    result_ext.decimals[1].bits[2] == 0 &&
    result_ext.decimals[1].bits[3] == 0;

  ck_assert_int_eq(result_value, 1);
}
END_TEST

TCase *create_s21_arithmetics_helpers_tcase(void) {
  TCase *tc_arithmetics_helpers = tcase_create("s21_arithmetics_helpers_test");

// void s21_add_ext(s21_decimal_ext value_1, s21_decimal_ext value_2, s21_decimal_ext *result);
  tcase_add_test(tc_arithmetics_helpers, test_s21_add);

  // s21_decimal handle_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
  tcase_add_test(tc_arithmetics_helpers, test_handle_div);

  // int s21_decimal_ext_div10(s21_decimal_ext *value)
  tcase_add_test(tc_arithmetics_helpers, test_s21_decimal_ext_div10);
  
  // void handle_mul_ext(s21_decimal_ext value_1_ext, s21_decimal value_2, s21_decimal_ext *result_ext)
  tcase_add_test(tc_arithmetics_helpers, test_handle_mul_ext);

  return tc_arithmetics_helpers;
}