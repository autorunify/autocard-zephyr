#include <getopt.h>
#include <stdlib.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/mfd/npm13xx.h>
#include <zephyr/logging/log.h>

#define NPM13XX_NODE(name) DT_NODELABEL(npm1300_##name)

LOG_MODULE_REGISTER(main, CONFIG_LOG_DEFAULT_LEVEL);

const struct device* pmic = DEVICE_DT_GET(NPM13XX_NODE(pmic));
static struct gpio_callback pmic_cb;

static void on_pmic_event(const struct device* dev, struct gpio_callback* cb,
                          uint32_t events) {
  if (events & BIT(NPM13XX_EVENT_CHG_COMPLETED)) {
    LOG_INF("NPM13XX_EVENT_CHG_COMPLETED");
  }
  if (events & BIT(NPM13XX_EVENT_CHG_ERROR)) {
    LOG_INF("NPM13XX_EVENT_CHG_ERROR");
  }
  if (events & BIT(NPM13XX_EVENT_BATTERY_DETECTED)) {
    // not trigger
    LOG_INF("NPM13XX_EVENT_BATTERY_DETECTED");
  }
  if (events & BIT(NPM13XX_EVENT_BATTERY_REMOVED)) {
    // not trigger
    LOG_INF("NPM13XX_EVENT_BATTERY_REMOVED");
  }
  if (events & BIT(NPM13XX_EVENT_SHIPHOLD_PRESS)) {
    LOG_INF("NPM13XX_EVENT_SHIPHOLD_PRESS");
  }
  if (events & BIT(NPM13XX_EVENT_SHIPHOLD_RELEASE)) {
    LOG_INF("NPM13XX_EVENT_SHIPHOLD_RELEASE");
  }
  if (events & BIT(NPM13XX_EVENT_VBUS_DETECTED)) {
    LOG_INF("NPM13XX_EVENT_VBUS_DETECTED");
  }
  if (events & BIT(NPM13XX_EVENT_VBUS_REMOVED)) {
    LOG_INF("NPM13XX_EVENT_VBUS_REMOVED");
  }
}

int main() {
  int err;

  if (!device_is_ready(pmic)) {
    LOG_ERR("pmic device not ready.");
    return -1;
  }

//   mfd_npm13xx_reg_write(pmic, 0x00U, 0x10U, 0x03U);

  gpio_init_callback(
      &pmic_cb, on_pmic_event,
      BIT(NPM13XX_EVENT_CHG_COMPLETED) | BIT(NPM13XX_EVENT_CHG_ERROR) |
          BIT(NPM13XX_EVENT_BATTERY_DETECTED) |
          BIT(NPM13XX_EVENT_BATTERY_REMOVED) |
          BIT(NPM13XX_EVENT_SHIPHOLD_PRESS) |
          BIT(NPM13XX_EVENT_SHIPHOLD_RELEASE) |
          BIT(NPM13XX_EVENT_VBUS_DETECTED) | BIT(NPM13XX_EVENT_VBUS_REMOVED)

  );

  err = mfd_npm13xx_add_callback(pmic, &pmic_cb);
  LOG_INF("pmic events ready. (%d)", err);
  return 0;
}