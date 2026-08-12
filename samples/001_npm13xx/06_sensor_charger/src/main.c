#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/drivers/sensor/npm13xx_charger.h>
#include <zephyr/logging/log.h>

#define NPM13XX_NODE(name) DT_NODELABEL(npm1300_##name)

LOG_MODULE_REGISTER(main);

static const struct device* charger = DEVICE_DT_GET(NPM13XX_NODE(charger));

int main() {
  if (!device_is_ready(charger)) {
    LOG_ERR("Charger device not ready.");
    return -1;
  }

  struct sensor_value sval;

  while (1) {
    sensor_sample_fetch(charger);

    sensor_channel_get(charger, SENSOR_CHAN_GAUGE_VOLTAGE, &sval);
    LOG_INF("V: %d.%03d ", sval.val1, sval.val2 / 1000);

    sensor_channel_get(charger, SENSOR_CHAN_GAUGE_AVG_CURRENT, &sval);
    LOG_INF("I: %s%d.%04d ", ((sval.val1 < 0) || (sval.val2 < 0)) ? "-" : "",
            abs(sval.val1), abs(sval.val2) / 100);

    sensor_channel_get(charger, SENSOR_CHAN_GAUGE_TEMP, &sval);
    LOG_INF("T: %s%d.%02d", ((sval.val1 < 0) || (sval.val2 < 0)) ? "-" : "",
            abs(sval.val1), abs(sval.val2) / 10000);

    sensor_channel_get(charger,
                       (enum sensor_channel)SENSOR_CHAN_NPM13XX_CHARGER_STATUS,
                       &sval);
    LOG_INF("Charger Status: %d", sval.val1);

    sensor_channel_get(
        charger, (enum sensor_channel)SENSOR_CHAN_NPM13XX_CHARGER_ERROR, &sval);
    LOG_INF("Charger ERROR: %d", sval.val1);

    sensor_attr_get(
        charger, (enum sensor_channel)SENSOR_CHAN_NPM13XX_CHARGER_VBUS_STATUS,
        (enum sensor_attribute)SENSOR_ATTR_NPM13XX_CHARGER_VBUS_PRESENT, &sval);
    LOG_INF("Charger VBUS: %s", sval.val1 ? "connected" : "disconnected");
    
    k_sleep(K_MSEC(5000));
  }

  return 0;
}