#include "../s21_decimal.h"

void print_decimal(char name[], s21_decimal value);
void print_decimal_ext(char name[], s21_decimal_ext value);

int main(void) {
  // s21_decimal a = init_s21_decimal();
  // s21_decimal b = init_s21_decimal();
  // s21_decimal c = init_s21_decimal();

  s21_decimal decimal_1 = {};
  decimal_1.bits[2] = 15 << 16;
  decimal_1.bits[3] = 10 << 16;
  print_decimal("decimal_1", decimal_1);
  s21_decimal decimal_2 = {};
  decimal_2.bits[1] = 43 << 8;
  decimal_2.bits[3] = 5 << 16;
  print_decimal("decimal_2", decimal_2);
  normalize_pow(&decimal_1, &decimal_2, 1);
  print_decimal("decimal_1", decimal_1);
  print_decimal("decimal_2", decimal_2);


  // a.bits[0] = 1;
  // a.bits[1] = 0;
  // a.bits[2] = 0;
  // increase_pow(&a, 28);
  // b.bits[0] = UINT_MAX;
  // b.bits[1] = UINT_MAX;
  // b.bits[2] = UINT_MAX;
  // s21_decimal_ext a_ext = extend_s21_decimal(a);


  // print_decimal("a", a);
  // print_decimal_ext("a_ext", a_ext);
  // print_decimal("b", b);
  // int result = s21_mul(a, b, &c);
  // print_decimal("a", a);
  // print_decimal("b", b);
  // print_decimal("c", c);
  // int bit = get_bit(&b, 127);

  // printf("result = %i\n", result);
  // printf("%i\n", 0b10000000);
  // printf("%i\n", bit);
  return 0;
}

void print_decimal(char name[], s21_decimal value) {
  int len = sizeof(value.bits) * BYTE_SIZE - 1;
  int index_byte;
  int index_bit;
  int bit;
  printf("%s = ", name);
  for (int i = len; i >= 0; i--) {
    index_byte = i / BYTE_SIZE;
    index_bit = i % BYTE_SIZE;
    char* ptr = (char *)&value + index_byte;
    bit = (*ptr & (1 << index_bit)) != 0;
    printf("%d", bit);
    if (i != len && (i % 8 == 0)) printf(" ");
  }
  printf("\n");
}

void print_decimal_ext(char name[], s21_decimal_ext value) {
  int len = sizeof(value) * BYTE_SIZE - 1;
  int bit;
  printf("%s = ", name);
  for (int i = len; i >= 0; i--) {
    bit = get_bit_ext(&value, i);
    printf("%d", bit);
    if (i != len && (i % 8 == 0)) printf(" ");
    if (i == 128) printf("\n\t");
  }
  printf("\n");
}