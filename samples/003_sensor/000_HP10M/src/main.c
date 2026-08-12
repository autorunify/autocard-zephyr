/*
 * Copyright (c) 2012-2014 Wind River Systems, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdio.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/led.h>
#include <zephyr/drivers/mfd/npm13xx.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/drivers/sensor/hp10m.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/pm/device.h>
#include <zephyr/pm/device_runtime.h>

LOG_MODULE_REGISTER(main);

const struct device* console = DEVICE_DT_GET(DT_CHOSEN(zephyr_console));
const struct device* HP10M = DEVICE_DT_GET(DT_NODELABEL(sensor_hp10m));
const struct device* pmic = DEVICE_DT_GET(DT_NODELABEL(npm1300_pmic));
const struct device* leds = DEVICE_DT_GET(DT_NODELABEL(npm1300_leds));
static struct gpio_callback pmic_cb;

static void on_pmic_event(const struct device* dev, struct gpio_callback* cb,
                          uint32_t events) {
  if (events & BIT(NPM13XX_EVENT_GPIO0_EDGE)) {
    // pm_device_runtime_put(console);
    // pm_device_runtime_put(console);
    // pm_device_runtime_disable(console);
    // pm_device_action_run(console, PM_DEVICE_ACTION_SUSPEND);

    led_off(leds, 2);
  }
  if (events & BIT(NPM13XX_EVENT_GPIO1_EDGE)) {
    // pm_device_action_run(console, PM_DEVICE_ACTION_RESUME);
    // pm_device_runtime_enable(console);
    // pm_device_runtime_get(console);
    // pm_device_runtime_get(console);

    led_on(leds, 2);
  }
}

int main(void) {
  int err;

  if (!device_is_ready(pmic)) {
    LOG_ERR("pmic device not ready.");
    return -1;
  }

  gpio_init_callback(
      &pmic_cb, on_pmic_event,
      BIT(NPM13XX_EVENT_GPIO0_EDGE) | BIT(NPM13XX_EVENT_GPIO1_EDGE));

  err = mfd_npm13xx_add_callback(pmic, &pmic_cb);
  LOG_INF("pmic gpio events ready. (%d)", err);

  if (!device_is_ready(leds)) {
    LOG_ERR("leds device not ready.");
    return -1;
  }

  if (!device_is_ready(HP10M)) {
    LOG_ERR("HP10M device not ready.");
    return -1;
  }

  LOG_INF("HP10M device ready.");

  struct sensor_value val;

  // pm_device_runtime_enable(console);
  // LOG_INF("pm_device_runtime_is_enabled: %d",pm_device_runtime_is_enabled(console));
  // pm_device_action_run(console, PM_DEVICE_ACTION_SUSPEND);
  // pm_device_action_run(console, PM_DEVICE_ACTION_RESUME);
  while (1) {
    k_sleep(K_MSEC(2000));

    err = sensor_sample_fetch(HP10M);
    if (err < 0) {
      LOG_ERR("HP10M sample fetch failed. %d", err);
      continue;
    }

    err = sensor_channel_get(HP10M, SENSOR_CHAN_HP10M_PRESS, &val);
    if (err < 0) {
      LOG_ERR("get SENSOR_CHAN_HP10M_PRESS failed. %d", err);
      continue;
    }

    LOG_INF("PRESS %lld", sensor_value_to_milli(&val));
    LOG_INF("USAGE %d", pm_device_runtime_usage(console));

    // err = sensor_channel_get(HP10M, SENSOR_CHAN_HP10M_RANGEH, &val);
    // if (err < 0) {
    //   LOG_ERR("get SENSOR_CHAN_HP10M_RANGEH failed. %d", err);
    //   continue;
    // }

    // LOG_INF("RANGEH %lld", sensor_value_to_milli(&val));

    // err = sensor_channel_get(HP10M, SENSOR_CHAN_HP10M_RANGEL, &val);
    // if (err < 0) {
    //   LOG_ERR("get SENSOR_CHAN_HP10M_RANGEL failed. %d", err);
    //   continue;
    // }

    // LOG_INF("RANGEL %lld", sensor_value_to_milli(&val));
  }

  // err = sensor_channel_get(HP10M,)

  return 0;
}
