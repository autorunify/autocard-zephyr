#include <bluetooth/mesh/sensor.h>
#include <math.h>
#include <string.h>
#include <zephyr/modules/bluetooth/mesh/ar_sensor_types.h>
#include <zephyr/sys/byteorder.h>

static inline float ar_mul_scalar_f(float val, const scalar_repr_t* repr) {
  return repr->flags & DIVIDE ? val / repr->value : val * repr->value;
}

static inline int64_t ar_mul_scalar(int64_t val, const scalar_repr_t* repr) {
  return repr->flags & DIVIDE ? DIV_ROUND_CLOSEST(val, repr->value)
                              : val * repr->value;
}

static inline float ar_div_scalar_f(float val, const scalar_repr_t* repr) {
  return repr->flags & DIVIDE ? val * repr->value : val / repr->value;
}

static inline int64_t ar_div_scalar(int64_t val, const scalar_repr_t* repr) {
  return repr->flags & DIVIDE ? val * repr->value
                              : DIV_ROUND_CLOSEST(val, repr->value);
}

static uint32_t ar_scalar_type_max(const struct bt_mesh_sensor_format* format) {
  const scalar_repr_t* repr = format->user_data;
  return (repr->flags & SIGNED) ? BIT64(8 * format->size - 1) - 1
                                : BIT64(8 * format->size) - 1;
}

static int32_t ar_scalar_type_min(const struct bt_mesh_sensor_format* format) {
  const scalar_repr_t* repr = format->user_data;
  return (repr->flags & SIGNED) ? -BIT64(8 * format->size - 1) : 0;
}

static int32_t ar_scalar_min(const struct bt_mesh_sensor_format* format) {
  const scalar_repr_t* repr = format->user_data;

  if (repr->flags & HAS_MIN) {
    return repr->min;
  }

  if (repr->flags & HAS_UNDEFINED_MIN) {
    return ar_scalar_type_min(format) + 1;
  }

  return ar_scalar_type_min(format);
}

static int64_t ar_scalar_max(const struct bt_mesh_sensor_format* format) {
  const scalar_repr_t* repr = format->user_data;

  if (repr->flags & HAS_MAX) {
    return repr->max;
  }

  uint32_t max_value = ar_scalar_type_max(format);

  if (repr->flags & HAS_INVALID) {
    max_value -= 2;
  } else if (repr->flags & HAS_UNDEFINED) {
    max_value -= 1;
  }

  return max_value;
}

static bool ar_scalar_unknown_raw(const struct bt_mesh_sensor_format* format,
                                  int64_t* val) {
  const scalar_repr_t* repr = format->user_data;

  if (repr->flags & HAS_UNDEFINED) {
    *val = ar_scalar_type_max(format);
  } else if (repr->flags & HAS_UNDEFINED_MIN) {
    *val = ar_scalar_type_min(format);
  } else if (repr->flags & HAS_UNDEFINED_MAX_MINUS_1) {
    *val = ar_scalar_type_max(format) - 1;
  } else {
    return false;
  }

  return true;
}

static bool ar_scalar_invalid_raw(const struct bt_mesh_sensor_format* format,
                                  int64_t* val) {
  const scalar_repr_t* repr = format->user_data;

  if (repr->flags & HAS_INVALID) {
    *val = ar_scalar_type_max(format) - 1;
    if (repr->flags & HAS_UNDEFINED_MAX_MINUS_1) {
      *val += 1;
    }
    return true;
  }

  return false;
}

static int ar_scalar_decode_raw(const struct bt_mesh_sensor_format* format,
                                const uint8_t* src, int64_t* raw) {
  const scalar_repr_t* repr = format->user_data;

  switch (format->size) {
    case 1:
      if (repr->flags & SIGNED) {
        *raw = (int8_t)*src;
      } else {
        *raw = *src;
      }
      break;
    case 2:
      if (repr->flags & SIGNED) {
        *raw = (int16_t)sys_get_le16(src);
      } else {
        *raw = sys_get_le16(src);
      }
      break;
    case 3:
      *raw = sys_get_le24(src);

      if ((repr->flags & SIGNED) && (*raw & BIT(24))) {
        *raw |= (BIT_MASK(8) << 24);
      }
      break;
      break;
    default:
      return -ERANGE;
  }

  return 0;
}

static int ar_scalar_encode_raw(const struct bt_mesh_sensor_format* format,
                                int64_t raw, uint8_t* dst) {
  switch (format->size) {
    case 1:
      *dst = raw;
      break;
    case 2:
      sys_put_le16(raw, dst);
      break;
    case 3:
      sys_put_le24(raw, dst);
      break;
    default:
      return -EIO;
  }
  return 0;
}

static enum bt_mesh_sensor_value_status ar_scalar_to_raw(
    const struct bt_mesh_sensor_value* sensor_val, int64_t* val) {
  if (ar_scalar_decode_raw(sensor_val->format, sensor_val->raw, val) != 0) {
    return BT_MESH_SENSOR_VALUE_CONVERSION_ERROR;
  }

  const scalar_repr_t* repr = sensor_val->format->user_data;
  int64_t max = ar_scalar_max(sensor_val->format);
  int32_t min = ar_scalar_min(sensor_val->format);

  if (*val == max && (repr->flags & HAS_HIGHER_THAN)) {
    return BT_MESH_SENSOR_VALUE_MAX_OR_GREATER;
  }

  if (*val == min && (repr->flags & HAS_LOWER_THAN)) {
    return BT_MESH_SENSOR_VALUE_MIN_OR_LESS;
  }

  if (IN_RANGE(*val, min, max)) {
    return BT_MESH_SENSOR_VALUE_NUMBER;
  }

  int64_t raw_nonnumeric;

  if (ar_scalar_unknown_raw(sensor_val->format, &raw_nonnumeric) &&
      *val == raw_nonnumeric) {
    return BT_MESH_SENSOR_VALUE_UNKNOWN;
  }

  if (ar_scalar_invalid_raw(sensor_val->format, &raw_nonnumeric) &&
      *val == raw_nonnumeric) {
    return BT_MESH_SENSOR_VALUE_INVALID;
  }

  return BT_MESH_SENSOR_VALUE_CONVERSION_ERROR;
}

static int ar_scalar_from_raw(const struct bt_mesh_sensor_format* format,
                              int64_t val,
                              struct bt_mesh_sensor_value* sensor_val) {
  int64_t max = ar_scalar_max(format);
  int32_t min = ar_scalar_min(format);
  int64_t clamped = CLAMP(val, min, max);

  if (ar_scalar_encode_raw(format, clamped, sensor_val->raw) != 0) {
    return -EIO;
  }

  sensor_val->format = format;

  return clamped != val ? -ERANGE : 0;
}

static int ar_scalar_compare(const struct bt_mesh_sensor_value* op1,
                             const struct bt_mesh_sensor_value* op2) {
  enum bt_mesh_sensor_value_status status;
  int64_t op1_raw, op2_raw;

  status = ar_scalar_to_raw(op1, &op1_raw);
  if (!bt_mesh_sensor_value_status_is_numeric(status)) {
    return -1;
  }
  status = ar_scalar_to_raw(op2, &op2_raw);
  if (!bt_mesh_sensor_value_status_is_numeric(status)) {
    return -1;
  }

  if (op1_raw > op2_raw) {
    return 1;
  } else if (op1_raw == op2_raw) {
    return 0;
  } else {
    return -1;
  }
}

static bool ar_scalar_delta_check(const struct bt_mesh_sensor_value* current,
                                  const struct bt_mesh_sensor_value* previous,
                                  const struct bt_mesh_sensor_deltas* deltas) {
  int64_t current_raw, previous_raw, delta_raw;
  const struct bt_mesh_sensor_value* delta;
  enum bt_mesh_sensor_value_status curr_status, prev_status;

  curr_status = ar_scalar_to_raw(current, &current_raw);
  prev_status = ar_scalar_to_raw(previous, &previous_raw);

  if (!bt_mesh_sensor_value_status_is_numeric(curr_status) ||
      !bt_mesh_sensor_value_status_is_numeric(prev_status)) {
    return curr_status != prev_status;
  }

  int64_t diff = current_raw - previous_raw;

  if (diff < 0) {
    diff = -diff;
    delta = &deltas->down;
  } else {
    delta = &deltas->up;
  }

  enum bt_mesh_sensor_value_status status = ar_scalar_to_raw(delta, &delta_raw);

  if (!bt_mesh_sensor_value_status_is_numeric(status)) {
    return false;
  }

  return diff > delta_raw;
}

static enum bt_mesh_sensor_value_status ar_scalar_to_float(
    const struct bt_mesh_sensor_value* sensor_val, float* val) {
  int64_t raw;
  enum bt_mesh_sensor_value_status status = ar_scalar_to_raw(sensor_val, &raw);

  if (val && bt_mesh_sensor_value_status_is_numeric(status)) {
    const scalar_repr_t* repr = sensor_val->format->user_data;
    *val = ar_mul_scalar_f(raw, repr);
  }

  return status;
}

static int ar_scalar_from_float(const struct bt_mesh_sensor_format* format,
                                float val,
                                struct bt_mesh_sensor_value* sensor_val) {
  const scalar_repr_t* repr = format->user_data;
  float raw_f = round(ar_div_scalar_f(val, repr));
  int64_t raw;

  if (raw_f >= INT64_MAX) {
    raw = INT64_MAX;
  } else if (raw_f <= INT64_MIN) {
    raw = INT64_MIN;
  } else {
    raw = raw_f;
  }
  return ar_scalar_from_raw(format, raw, sensor_val);
}

static enum bt_mesh_sensor_value_status ar_scalar_to_micro(
    const struct bt_mesh_sensor_value* sensor_val, int64_t* val) {
  int64_t raw;
  enum bt_mesh_sensor_value_status status = ar_scalar_to_raw(sensor_val, &raw);

  if (val && bt_mesh_sensor_value_status_is_numeric(status)) {
    const scalar_repr_t* repr = sensor_val->format->user_data;

    *val = ar_mul_scalar(raw * 1000000LL, repr);
  }

  return status;
}

static int ar_scalar_from_micro(const struct bt_mesh_sensor_format* format,
                                int64_t val,
                                struct bt_mesh_sensor_value* sensor_val) {
  const scalar_repr_t* repr = format->user_data;
  int64_t raw =
      ar_div_scalar(val / 1000000, repr) +
      DIV_ROUND_CLOSEST(ar_div_scalar(val % 1000000, repr), 1000000LL);

  return ar_scalar_from_raw(format, raw, sensor_val);
}

static int ar_scalar_from_special_status(
    const struct bt_mesh_sensor_format* format,
    enum bt_mesh_sensor_value_status status,
    struct bt_mesh_sensor_value* sensor_val) {
  const scalar_repr_t* repr = format->user_data;
  int64_t raw;

  switch (status) {
    case BT_MESH_SENSOR_VALUE_UNKNOWN:
      if (!ar_scalar_unknown_raw(format, &raw)) {
        return -ERANGE;
      }
      break;
    case BT_MESH_SENSOR_VALUE_INVALID:
      if (!ar_scalar_invalid_raw(format, &raw)) {
        return -ERANGE;
      }
      break;
    case BT_MESH_SENSOR_VALUE_MAX_OR_GREATER:
      if (!(repr->flags & HAS_HIGHER_THAN)) {
        return -ERANGE;
      }
      raw = ar_scalar_max(format);
      break;
    case BT_MESH_SENSOR_VALUE_MIN_OR_LESS:
      if (!(repr->flags & HAS_LOWER_THAN)) {
        return -ERANGE;
      }
      raw = ar_scalar_min(format);
      break;
    default:
      return -ERANGE;
  }

  sensor_val->format = format;
  return ar_scalar_encode_raw(format, raw, sensor_val->raw);
}

struct bt_mesh_sensor_format_cb ar_sensor_format_cb = {
    .compare = ar_scalar_compare,
    .delta_check = ar_scalar_delta_check,
    .to_float = ar_scalar_to_float,
    .from_float = ar_scalar_from_float,
    .to_micro = ar_scalar_to_micro,
    .from_micro = ar_scalar_from_micro,
    .from_special_status = ar_scalar_from_special_status,
};