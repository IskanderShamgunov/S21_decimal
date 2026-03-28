#include "s21_decimal.h"

// initialize
s21_decimal init_s21_decimal(void) {
  s21_decimal result = {};
  return result;
}

s21_decimal_ext init_s21_decimal_ext(void) {
  s21_decimal_ext result = {.decimals[0] = init_s21_decimal(), .decimals[1] = init_s21_decimal()};
  return result;
}

// binary
int get_bit(const s21_decimal *value, int bit_index) {
  int result = -1;
  if (bit_index >= 0 && bit_index < S21_DECIMAL_SIZE) {
    int byte_index = bit_index / BYTE_SIZE;
    bit_index %= BYTE_SIZE;
    unsigned char* ptr = (unsigned char *)value->bits + byte_index;
    result = (*ptr & (1U << bit_index)) != 0;
  }
  return result;
}

void set_bit(s21_decimal *value, int bit_value, int bit_index) {
  if (bit_index >= 0 && bit_index < S21_DECIMAL_SIZE) {
    int byte_index = bit_index / BYTE_SIZE;
    bit_index %= BYTE_SIZE;
    unsigned char* ptr = (unsigned char *)value->bits + byte_index;
    if (bit_value == 1) 
      *ptr = *ptr | (1U << bit_index);
    if (bit_value == 0)
      *ptr = *ptr & ~(1U << bit_index);
  }
}

int get_sign(const s21_decimal *value) {
  return get_bit(value, S21_DECIMAL_SIGN_POS);
}

void set_sign(s21_decimal *value, int sign_value) {
  return set_bit(value, sign_value, S21_DECIMAL_SIGN_POS);
}

int get_pow(const s21_decimal *value) {
  char *pow = (char *)&value->bits + (S21_DECIMAL_POW_POS_START / BYTE_SIZE);
  return (int)*pow;
}

void set_pow(s21_decimal *value, int pow_value) {
  if (pow_value <= 28 && pow_value >= 0) {
    char *pow = (char *)value->bits + (S21_DECIMAL_POW_POS_START / BYTE_SIZE);
    *pow = pow_value;
  }
}

void set_all_bits(s21_decimal *value, int bits_value) {
  if (bits_value) {
    value->bits[0] = -1;
    value->bits[1] = -1;
    value->bits[2] = -1;
  } else {
    value->bits[0] = 0;
    value->bits[1] = 0;
    value->bits[2] = 0;
  }
}

void invert_bits(s21_decimal *value, int highest_index) {
  if (highest_index >= 0 && highest_index < S21_DECIMAL_VALUE_SIZE) {
    int byte_index, bit_index;
    for (int i = 0; i <= highest_index; i++) {
      byte_index = i / BYTE_SIZE;
      bit_index = i % BYTE_SIZE;
      unsigned char* ptr = (unsigned char *)value->bits + byte_index;
      *ptr ^= (1U << bit_index);
    }
  }
}

void s21_decimal_shift_right(s21_decimal *value, int shift) {
  if (shift < S21_DECIMAL_VALUE_SIZE) {
    int minory_bits[2] = {0};
    int minory_bit_pos[2] = {
      BYTE_SIZE * sizeof(int), // 32
      BYTE_SIZE * sizeof(int) * 2 // 64
    };
    
    for (int i = 0; i < shift; i++) {
      minory_bits[0] = get_bit(value, minory_bit_pos[0]);
      minory_bits[1] = get_bit(value, minory_bit_pos[1]);
      value->bits[0] >>= 1U;
      value->bits[1] >>= 1U;
      value->bits[2] >>= 1U;
      set_bit(value, minory_bits[0], minory_bit_pos[0] - 1);
      set_bit(value, minory_bits[1], minory_bit_pos[1] - 1);
      set_bit(value, 0, S21_DECIMAL_VALUE_SIZE - 1);
    }
  } else {
    value->bits[0] = 0;
    value->bits[1] = 0;
    value->bits[2] = 0;
  }
}

void s21_decimal_shift_left(s21_decimal *value, int shift) {
  if (shift < S21_DECIMAL_VALUE_SIZE) {
    int elder_bits[2] = {0};
    int elder_bit_pos[2] = {
      (BYTE_SIZE * sizeof(int)) - 1, // 31
      (BYTE_SIZE * sizeof(int) * 2) - 1 // 63
    };
    
    for (int i = 0; i < shift; i++) {
      elder_bits[0] = get_bit(value, elder_bit_pos[0]);
      elder_bits[1] = get_bit(value, elder_bit_pos[1]);
      value->bits[0] <<= 1U;
      value->bits[1] <<= 1U;
      value->bits[2] <<= 1U;
      set_bit(value, elder_bits[0], elder_bit_pos[0] + 1);
      set_bit(value, elder_bits[1], elder_bit_pos[1] + 1);
    }
  } else {
    value->bits[0] = 0;
    value->bits[1] = 0;
    value->bits[2] = 0;
  }
}

// extended type binary
int get_bit_ext(const s21_decimal_ext *value, int bit_index) {
  int result = -1;
  if (bit_index >= 0 && bit_index < S21_DECIMAL_EXT_SIZE) {
    int decimals_index = bit_index / (S21_DECIMAL_SIGN_POS + 1);
    bit_index %= (S21_DECIMAL_SIGN_POS + 1);
    const s21_decimal *ptr = &(value->decimals[decimals_index]);
    result = get_bit(ptr, bit_index);
  }
  return result;
}

void set_bit_ext(s21_decimal_ext *value, int bit_value, int bit_index) {
  if (bit_index >= 0 && bit_index < S21_DECIMAL_EXT_SIZE) {
    int decimals_index = bit_index / (S21_DECIMAL_SIGN_POS + 1);
    bit_index %= (S21_DECIMAL_SIGN_POS + 1);
    s21_decimal *ptr = &value->decimals[decimals_index];
    set_bit(ptr, bit_value, bit_index);
  }
}

void s21_decimal_ext_shift_left(s21_decimal_ext *value, int shift) {
  if (shift < S21_DECIMAL_EXT_SIZE) {
    int elder_bits[7] = {0};
    int elder_bit_pos[7] = {
      (BYTE_SIZE * sizeof(int)) - 1, // 31
      (BYTE_SIZE * sizeof(int) * 2) - 1, // 63
      (BYTE_SIZE * sizeof(int) * 3) - 1, // 95
      (BYTE_SIZE * sizeof(int) * 4) - 1, // 127
      (BYTE_SIZE * sizeof(int) * 5) - 1, // 159
      (BYTE_SIZE * sizeof(int) * 6) - 1, // 191
      (BYTE_SIZE * sizeof(int) * 7) - 1  // 223
    };
    int bits_arr_len = sizeof(elder_bits) / sizeof(*elder_bits);
    int decimals_len = sizeof(value->decimals[0].bits) / sizeof (value->decimals[0].bits[0]);
    int decimals_index;
    int bits_index;

    for (int i = 0; i < shift; i++) {
      for (int k = 0; k < bits_arr_len; k++) {
        elder_bits[k] = get_bit_ext(value, elder_bit_pos[k]);
      }
      for (int n = 0; n < S21_DECIMAL_EXT_SIZE / BYTE_SIZE / (int)sizeof(int); n++) {
        decimals_index = n / decimals_len;
        bits_index = n % decimals_len;
        value->decimals[decimals_index].bits[bits_index] <<= 1U;
      }
      for (int t = 0; t < bits_arr_len; t++) {
        set_bit_ext(value, elder_bits[t], elder_bit_pos[t] + 1);
      }
    }
  } else {
    *value = init_s21_decimal_ext();
  }
}

// checks
int s21_is_zero(s21_decimal value) {
  return (value.bits[0] == 0 && value.bits[1] == 0 && value.bits[2] == 0);
}

arithmetics_status check_overflow(s21_decimal value) {
  arithmetics_status status = OK;
  unsigned char *ptr;
  ptr = (unsigned char *)&value.bits[0] + (sizeof(int) * 4) - 1;
  status = !(*ptr == 0 || *ptr == 0b10000000) || status;
  ptr--;
  status = !(*ptr <= 28) || status;
  ptr--;
  status = !(*ptr == 0) || status;
  ptr--;
  status = !(*ptr == 0) || status;
  return status;
}

arithmetics_status check_overflow_ext(s21_decimal_ext value) {
  return (value.decimals[0].bits[3] != 0
       || value.decimals[1].bits[0] != 0
       || value.decimals[1].bits[1] != 0
       || value.decimals[1].bits[2] != 0
       || value.decimals[1].bits[3] != 0);
}

// operations on powers
void normalize_pow(s21_decimal *value_1, s21_decimal *value_2, int forced) {
  if (get_pow(value_1) != get_pow(value_2)) {
    s21_decimal *gt_pow_ptr;
    s21_decimal *less_pow_ptr;
    int pow_1 = get_pow(value_1);
    int pow_2 = get_pow(value_2);
    int pow_delta = abs(pow_1 - pow_2);
    gt_pow_ptr =  pow_1 > pow_2 ? value_1 : value_2;
    less_pow_ptr = pow_1 < pow_2 ? value_1 : value_2;

    decrease_pow(gt_pow_ptr, pow_delta, 0);
    pow_delta = abs(get_pow(value_1) - get_pow(value_2));
    increase_pow(less_pow_ptr, pow_delta);
    pow_delta = abs(get_pow(value_1) - get_pow(value_2));
    if (forced && pow_delta != 0) {
      decrease_pow(gt_pow_ptr, pow_delta, 1);
    }
  }
}

int get_remainder(s21_decimal value, int divider) {
  int r = 0;
  for (int i = S21_DECIMAL_VALUE_SIZE - 1; i >= 0; i--) {
    r = (r*2 + get_bit(&value, i)) % divider;
  }
  return r;
}

void increase_pow(s21_decimal *value, int scale) {
  int pow = get_pow(value);
  set_pow(value, 0);
  int sign = get_sign(value);
  set_sign(value, 0);
  
  int overflow = 0;
  s21_decimal value_tmp = *value;
  s21_decimal multiplier = init_s21_decimal();
  multiplier.bits[0] = 10;

  while (pow < 28 && scale && !overflow) {
    overflow = s21_mul(value_tmp, multiplier, &value_tmp);
    if (!overflow) {
      *value = value_tmp;
      pow++;
      scale--;
    }
  }
  
  set_pow(value, pow);
  set_sign(value, sign);
}

void decrease_pow(s21_decimal *value, int scale, int forced) {
  int is_zero = s21_is_zero(*value);
  if (!is_zero) {
    int pow = get_pow(value);
    set_pow(value, 0);
    int sign = get_sign(value);
    set_sign(value, 0);

    s21_decimal tmp_result = init_s21_decimal();
    s21_decimal divider = init_s21_decimal();
    divider.bits[0] = 10;
    s21_decimal rounder = init_s21_decimal();
    rounder.bits[0] = 1;
    int div_reminder = get_remainder(*value, 10);
    int cycle_flag = (forced || (div_reminder = get_remainder(*value, 10)) == 0) && pow > 0 && scale > 0 && !s21_is_zero(*value);

    while (cycle_flag) {
      handle_div(*value, divider, &tmp_result);
      *value = tmp_result;
      tmp_result = init_s21_decimal();
      pow--;
      scale--;
      cycle_flag = (forced || get_remainder(*value, 10) == 0) && pow > 0 && scale > 0 && !s21_is_zero(*value);
      if (forced && div_reminder >= 5 && !cycle_flag) s21_add(*value, rounder, value);
      div_reminder = get_remainder(*value, 10);
    }

    set_pow(value, pow);
    set_sign(value, sign);
  }
  if (is_zero) {
    set_pow(value, 0);
    set_sign(value, 0);
  }
}

// arithmetics helpers
void s21_add_ext(s21_decimal_ext value_1, s21_decimal_ext value_2, s21_decimal_ext *result) {  
  int bit_1;
  int bit_2;
  int bit_result = 0;
  int t = 0;

  for (int i = 0; i < S21_DECIMAL_EXT_SIZE; i++) {
    bit_1 = get_bit_ext(&value_1, i);
    bit_2 = get_bit_ext(&value_2, i);
    bit_result = t ^ (bit_1 ^ bit_2);
    t = ((bit_1 ^ bit_2) & t) | (bit_1 & bit_2);
    set_bit_ext(result, bit_result, i);
  }
}

s21_decimal handle_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  s21_decimal tmp = init_s21_decimal();
  int bit;

  for (int i = S21_DECIMAL_VALUE_SIZE - 1; i >= 0; i--) {
    s21_decimal_shift_left(&tmp, 1);
    bit = get_bit(&value_1, i);
    set_bit(&tmp, bit, 0);
    if (s21_is_greater_or_equal(tmp, value_2)) {
      set_bit(result, 1, i);
      s21_sub(tmp, value_2, &tmp);
    }
  }
  return tmp;
}

int s21_decimal_ext_div10(s21_decimal_ext *value) {
  s21_decimal_ext result = init_s21_decimal_ext();
  s21_decimal_ext tmp = init_s21_decimal_ext();

  for (int i = S21_DECIMAL_EXT_MUL_SIZE_MAX - 1; i >= 0; i--) {
    s21_decimal_ext_shift_left(&tmp, 1);
    set_bit_ext(&tmp, get_bit_ext(value, i), 0);
    if (tmp.decimals[0].bits[0] >= 10) {
      set_bit_ext(&result, 1, i);
      tmp.decimals[0].bits[0] -= 10;
    }
  }
  *value = result;
  return tmp.decimals[0].bits[0];
}

void handle_mul_ext(s21_decimal_ext value_1_ext, s21_decimal value_2, s21_decimal_ext *result_ext) {
  *result_ext = init_s21_decimal_ext();
  int bit;
  s21_decimal_ext tmp_ext;

  for (int i = 0; !s21_is_zero(value_2); i++) {
    bit = get_bit(&value_2, 0);
    tmp_ext = init_s21_decimal_ext();

    if (bit) {
      tmp_ext = value_1_ext;
    }

    s21_decimal_ext_shift_left(&tmp_ext, i);
    s21_add_ext(*result_ext, tmp_ext, result_ext);
    s21_decimal_shift_right(&value_2, 1);
  }
}