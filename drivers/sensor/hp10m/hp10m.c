#include <errno.h>
#include <math.h>
#include <string.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/drivers/sensor/hp10m.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/pm/device.h>
#include <zephyr/pm/device_runtime.h>

struct sensor_hp10m_config {
  struct i2c_dt_spec i2c;
  struct gpio_dt_spec pd;
};

struct sensor_hp10m_data {
  uint8_t press_dot;
  float press_rangeH;
  float press_rangeL;
  float press_value;
};

LOG_MODULE_REGISTER(HP10M, CONFIG_SENSOR_LOG_LEVEL);

#ifdef CONFIG_PM_DEVICE
static int pm_hp10m_action(const struct device* dev,
                           enum pm_device_action action) {
  const struct sensor_hp10m_config* config = dev->config;

  LOG_DBG("ACTION: %d %s", action, dev->name);

  if (config->pd.port == NULL) {
    return 0;
  }

  switch (action) {
    case PM_DEVICE_ACTION_SUSPEND:
      gpio_pin_set_dt(&config->pd, 0);
      break;
    case PM_DEVICE_ACTION_RESUME:
      gpio_pin_set_dt(&config->pd, 1);
      k_sleep(K_MSEC(5));
      break;
    default:
      return -ENOTSUP;
  }

  return 0;
}
#endif

static int sensor_hp10m_sample_fetch(const struct device* dev,
                                     enum sensor_channel chan) {
  const struct sensor_hp10m_config* config = dev->config;
  struct sensor_hp10m_data* data = dev->data;
  int err;

  uint8_t addr, rlen;
  uint8_t buff[6];
  int32_t i32v;

  if (chan == SENSOR_CHAN_ALL || chan == SENSOR_CHAN_PRESS) {
    addr = 0x06;
    rlen = 3;
  } else {
    LOG_ERR("Unsupported sensor channel");
    return -ENOTSUP;
  }

  err = pm_device_runtime_get(dev);
  if (err < 0) return err;

  memset(buff, 0, sizeof(buff));
  err = i2c_write_read_dt(&config->i2c, &addr, 1, buff, rlen);

  pm_device_runtime_put(dev);
  if (err < 0) return err;

  uint8_t* bptr = buff;
  if (chan == SENSOR_CHAN_ALL || chan == SENSOR_CHAN_PRESS) {
    i32v = 0;
    i32v |= ((uint32_t)bptr[0]) << 16;
    i32v |= ((uint32_t)bptr[1]) << 8;
    i32v |= ((uint32_t)bptr[2]) << 0;
    i32v &= 0xFFFFFF;
    if (bptr[0] & 0x80) i32v |= 0xFF000000;

    data->press_value =
        (data->press_rangeH - data->press_rangeL) *
            ((float)(((double)i32v - 0x800000 * 0.1) / (0x800000 * 0.8))) +
        data->press_rangeL;

    LOG_DBG("press_value:%f", (double)data->press_value);
  }

  return 0;
}

static int sensor_hp10m_channel_get(const struct device* dev,
                                    enum sensor_channel chan,
                                    struct sensor_value* valp) {
  struct sensor_hp10m_data* data = dev->data;

  memset(valp, 0, sizeof(struct sensor_value));

  if (chan == (enum sensor_channel)SENSOR_CHAN_HP10M_PRESS) {
    sensor_value_from_milli(valp, (int64_t)(data->press_value * 1000));
  }

  if (chan == (enum sensor_channel)SENSOR_CHAN_HP10M_RANGEH) {
    sensor_value_from_milli(valp, (int64_t)(data->press_rangeH * 1000));
  }

  if (chan == (enum sensor_channel)SENSOR_CHAN_HP10M_RANGEL) {
    sensor_value_from_milli(valp, (int64_t)(data->press_rangeL * 1000));
  }

  return 0;
}

static int sensor_hp10m_init(const struct device* dev) {
  const struct sensor_hp10m_config* config = dev->config;
  struct sensor_hp10m_data* data = dev->data;
  int err = 0;

  memset(data, 0, sizeof(struct sensor_hp10m_data));

  if (!i2c_is_ready_dt(&config->i2c)) {
    LOG_ERR("I2C bus not ready!");
    return -ENODEV;
  }

  if (config->pd.port != NULL) {
    if (!gpio_is_ready_dt(&config->pd)) {
      LOG_ERR("pd-gpios not ready!");
      return -ENODEV;
    }

    gpio_flags_t flags = GPIO_OUTPUT | GPIO_OUTPUT_INIT_HIGH | GPIO_ACTIVE_LOW;
    err = gpio_pin_configure_dt(&config->pd, flags);
    if (err < 0) {
      return err;
    }
  }

  LOG_DBG("Device setup complete.");

  pm_device_init_suspended(dev);
  err = pm_device_action_run(dev, PM_DEVICE_ACTION_RESUME);
  if (err < 0) return err;

  uint8_t addr;
  uint8_t buff[5];

  addr = 0xC5;
  memset(buff, 0, sizeof(buff));
  err = i2c_write_read_dt(&config->i2c, &addr, 1, buff, 4);
  if (err < 0) return err;

  addr = 0xCF;
  err = i2c_write_read_dt(&config->i2c, &addr, 1, buff + 4, 1);
  if (err < 0) return err;

  data->press_dot = (buff[4] >> 5) & 0x07;
  LOG_DBG("press_dot:%d", data->press_dot);

  data->press_rangeL = (float)((int16_t)(((uint16_t)buff[0] << 8) + buff[1])) /
                       (float)pow(10, data->press_dot);
  LOG_DBG("press_rangeL:%f", (double)data->press_rangeL);

  data->press_rangeH = (float)((int16_t)(((uint16_t)buff[2] << 8) + buff[3])) /
                       (float)pow(10, data->press_dot);
  LOG_DBG("press_rangeH:%f", (double)data->press_rangeH);

  LOG_DBG("Driver init complete.");

  return 0;
}

static DEVICE_API(sensor, hp10m_driver_api) = {
    .sample_fetch = sensor_hp10m_sample_fetch,
    .channel_get = sensor_hp10m_channel_get,
};

#define SENSOR_HP10M_DEFINE(n)                                                 \
  static struct sensor_hp10m_data sensor_hp10m_data##n;                        \
                                                                               \
  static const struct sensor_hp10m_config sensor_hp10m_config##n = {           \
      .i2c = I2C_DT_SPEC_INST_GET(n),                                          \
      .pd = GPIO_DT_SPEC_INST_GET_OR(n, pd_gpios, {0}),                        \
  };                                                                           \
                                                                               \
  PM_DEVICE_DT_INST_DEFINE(n, pm_hp10m_action);                                \
  SENSOR_DEVICE_DT_INST_DEFINE(n, sensor_hp10m_init, PM_DEVICE_DT_INST_GET(n), \
                               &sensor_hp10m_data##n, &sensor_hp10m_config##n, \
                               POST_KERNEL, CONFIG_SENSOR_INIT_PRIORITY,       \
                               &hp10m_driver_api);

#define DT_DRV_COMPAT autocard_hp10m
DT_INST_FOREACH_STATUS_OKAY(SENSOR_HP10M_DEFINE)