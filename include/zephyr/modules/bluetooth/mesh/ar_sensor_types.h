#ifndef __AR_SENSOR_TYPES_H__
#define __AR_SENSOR_TYPES_H__

#include <bluetooth/mesh/sensor.h>

extern struct bt_mesh_sensor_format_cb ar_sensor_format_cb;

typedef enum {
  UNSIGNED = 0,
  SIGNED = BIT(0),
  DIVIDE = BIT(1),

  HAS_INVALID = BIT(2),
  HAS_UNDEFINED = BIT(3),
  HAS_UNDEFINED_MIN = BIT(4),
  HAS_UNDEFINED_MAX_MINUS_1 = BIT(5),

  HAS_MAX_MIN = BIT(6) | BIT(7),
  HAS_MAX = BIT(6),
  HAS_MIN = BIT(7),
  HAS_LOWER_THAN = BIT(8),
  HAS_HIGHER_THAN = BIT(9),
} scalar_flags_t;

typedef struct {
  scalar_flags_t flags;
  int32_t min;
  uint32_t max;
  int64_t value;
} scalar_repr_t;

#define BRANCHLESS_ABS8(x) (((x) + ((x) >> 7)) ^ ((x) >> 7))

#define SCALAR(mul, bin)                                         \
  ((double)(mul) * (double)((bin) >= 0                           \
                                ? (1ULL << BRANCHLESS_ABS8(bin)) \
                                : (1.0 / (1ULL << BRANCHLESS_ABS8(bin)))))

#define SCALAR_IS_DIV(_scalar) ((_scalar) > -1.0 && (_scalar) < 1.0)

#define AR_SCALAR_REPR_DEFINE(_var, _scalar, _flags, _min, _max)            \
  static const scalar_repr_t scalar_repr_##_var = {                         \
      .flags = ((_flags) | (SCALAR_IS_DIV(_scalar) ? DIVIDE : 0)),          \
      .min = _min,                                                          \
      .max = _max,                                                          \
      .value =                                                              \
          ((SCALAR_IS_DIV(_scalar) ? (1.0 / (_scalar)) : (_scalar)) + 0.5), \
  }

#ifdef CONFIG_BT_MESH_SENSOR_LABELS
#define AR_SENSOR_UNIT_DEFINE(_var, _symbol)                     \
  static const struct bt_mesh_sensor_unit sensor_unit_##_var = { \
      .name = _name,                                             \
      .symbol = _symbol,                                         \
  }

#define AR_SENSOR_FORMAT_MIN_MAX_DEFINE(_var, _size, _flags, _unit, _scalar, \
                                        _min, _max)                          \
  AR_SCALAR_REPR_DEFINE(_var, _scalar, (_flags | HAS_MAX_MIN), _min, _max);  \
  static const struct bt_mesh_sensor_format sensor_format_##_var = {         \
      .cb = &ar_sensor_format_cb,                                            \
      .unit = &sensor_unit_##_unit,                                          \
      .size = _size,                                                         \
      .user_data = &scalar_repr_##_var,                                      \
  }

#define AR_SENSOR_FORMAT_MAX_DEFINE(_var, _size, _flags, _unit, _scalar, _max) \
  AR_SCALAR_REPR_DEFINE(_var, _scalar, (_flags | HAS_MAX), 0, _max);           \
  static const struct bt_mesh_sensor_format sensor_format_##_var = {           \
      .cb = &ar_sensor_format_cb,                                              \
      .unit = &sensor_unit_##_unit,                                            \
      .size = _size,                                                           \
      .user_data = &scalar_repr_##_var,                                        \
  }

#define AR_SENSOR_FORMAT_MIN_DEFINE(_var, _size, _flags, _unit, _scalar, _min) \
  AR_SCALAR_REPR_DEFINE(_var, _scalar, (_flags | HAS_MIN), _min, 0);           \
  static const struct bt_mesh_sensor_format sensor_format_##_var = {           \
      .cb = &ar_sensor_format_cb,                                              \
      .unit = &sensor_unit_##_unit,                                            \
      .size = _size,                                                           \
      .user_data = &scalar_repr_##_var,                                        \
  }

#define AR_SENSOR_FORMAT_DEFINE(_var, _size, _flags, _unit, _scalar) \
  AR_SCALAR_REPR_DEFINE(_var, _scalar, (_flags), 0, 0);              \
  static const struct bt_mesh_sensor_format sensor_format_##_var = { \
      .cb = &ar_sensor_format_cb,                                    \
      .unit = &sensor_unit_##_unit,                                  \
      .size = _size,                                                 \
      .user_data = &scalar_repr_##_var,                              \
  }

#define CHANNEL(_name, _format)           \
  {                                       \
      .format = &sensor_format_##_format, \
      .name = _name,                      \
  }

#else
#define AR_SENSOR_FORMAT_MIN_MAX_DEFINE(_var, _size, _flags, _unit, _scalar, \
                                        _min, _max)                          \
  AR_SCALAR_REPR_DEFINE(_var, _scalar, (_flags | HAS_MAX_MIN), _min, _max);  \
  static const struct bt_mesh_sensor_format sensor_format_##_var = {         \
      .cb = &ar_sensor_format_cb,                                            \
      .size = _size,                                                         \
      .user_data = &scalar_repr_##_var,                                      \
  }

#define AR_SENSOR_FORMAT_MAX_DEFINE(_var, _size, _flags, _unit, _scalar, _max) \
  AR_SCALAR_REPR_DEFINE(_var, _scalar, (_flags | HAS_MAX), 0, _max);           \
  static const struct bt_mesh_sensor_format sensor_format_##_var = {           \
      .cb = &ar_sensor_format_cb,                                              \
      .size = _size,                                                           \
      .user_data = &scalar_repr_##_var,                                        \
  }

#define AR_SENSOR_FORMAT_MIN_DEFINE(_var, _size, _flags, _unit, _scalar, _min) \
  AR_SCALAR_REPR_DEFINE(_var, _scalar, (_flags | HAS_MIN), _min, 0);           \
  static const struct bt_mesh_sensor_format sensor_format_##_var = {           \
      .cb = &ar_sensor_format_cb,                                              \
      .size = _size,                                                           \
      .user_data = &scalar_repr_##_var,                                        \
  }

#define AR_SENSOR_FORMAT_DEFINE(_var, _size, _flags, _unit, _scalar) \
  AR_SCALAR_REPR_DEFINE(_var, _scalar, (_flags), 0, 0);              \
  static const struct bt_mesh_sensor_format sensor_format_##_var = { \
      .cb = &ar_sensor_format_cb,                                    \
      .size = _size,                                                 \
      .user_data = &scalar_repr_##_var,                              \
  }

#define CHANNEL(_name, _format)           \
  {                                       \
      .format = &sensor_format_##_format, \
  }

#endif

#define SETTING(_var, _get, _set)  \
  {                                \
      .type = &sensor_type_##_var, \
      .get = _get,                 \
      .set = _set,                 \
  }

#define AR_SENSOR_CHANNELS_DEFINE(_var, ...)                              \
  static const struct bt_mesh_sensor_channel sensor_channels_##_var[] = { \
      __VA_ARGS__,                                                        \
  }

#define AR_SENSOR_SETTINGS_DEFINE(_var, ...)                              \
  static const struct bt_mesh_sensor_setting sensor_settings_##_var[] = { \
      __VA_ARGS__,                                                        \
  }

#define AR_SENSOR_TYPE_DEFINE(_var, _id)                         \
  static const struct bt_mesh_sensor_type sensor_type_##_var = { \
      .id = _id,                                                 \
      .channels = sensor_channels_##_var,                        \
      .channel_count = ARRAY_SIZE(sensor_channels_##_var),       \
  };

#define AR_SENSOR_DEFINE(_var, _id, _get)        \
  AR_SENSOR_TYPE_DEFINE(_var, _id)               \
  static struct bt_mesh_sensor sensor_##_var = { \
      .type = &sensor_type_##_var,               \
      .get = _get,                               \
  }

#define AR_SENSOR_DEFINE_WITH_SETTINGS(_var, _id, _get, _settings) \
  AR_SENSOR_TYPE_DEFINE(_var, _id)                                 \
  static struct bt_mesh_sensor sensor_##_var = {                   \
      .type = &sensor_type_##_var,                                 \
      .get = _get,                                                 \
      .settings =                                                  \
          {                                                        \
              .list = sensor_settings_##_settings,                 \
              .count = ARRAY_SIZE(sensor_settings_##_settings),    \
          },                                                       \
  }

#define AR_SENSOR_DECLARE(_var) &sensor_##_var

#endif