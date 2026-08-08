/*
 * Copyright (c) 2012-2014 Wind River Systems, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdio.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/drivers/sensor/hp10m.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(main, CONFIG_LOG_DEFAULT_LEVEL);

const struct device* HP10M = DEVICE_DT_GET(DT_NODELABEL(sensor_hp10m));

int main(void) {
  int err;

  if (!device_is_ready(HP10M)) {
    LOG_ERR("HP10M device not ready.");
    return -1;
  }

  LOG_INF("HP10M device ready.");

  struct sensor_value val;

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

    err = sensor_channel_get(HP10M, SENSOR_CHAN_HP10M_RANGEH, &val);
    if (err < 0) {
      LOG_ERR("get SENSOR_CHAN_HP10M_RANGEH failed. %d", err);
      continue;
    }

    LOG_INF("RANGEH %lld", sensor_value_to_milli(&val));

    err = sensor_channel_get(HP10M, SENSOR_CHAN_HP10M_RANGEL, &val);
    if (err < 0) {
      LOG_ERR("get SENSOR_CHAN_HP10M_RANGEL failed. %d", err);
      continue;
    }

    LOG_INF("RANGEL %lld", sensor_value_to_milli(&val));
  }

  // err = sensor_channel_get(HP10M,)

  return 0;
}
