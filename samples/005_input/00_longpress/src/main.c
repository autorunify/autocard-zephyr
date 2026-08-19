#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/mfd/npm13xx.h>
#include <zephyr/input/input.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#define NPM13XX_NODE(name) DT_NODELABEL(npm1300_##name)

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

const struct device* pmic = DEVICE_DT_GET(NPM13XX_NODE(pmic));
const struct device* const lpdev = DEVICE_DT_GET(DT_NODELABEL(longpress));
static struct gpio_callback pmic_cb;

static void on_pmic_event(const struct device* dev, struct gpio_callback* cb,
                          uint32_t events) {
  if (events & BIT(NPM13XX_EVENT_SHIPHOLD_PRESS)) {
    input_report_key(lpdev, INPUT_KEY_0, 1, true, K_FOREVER);
  }
  if (events & BIT(NPM13XX_EVENT_SHIPHOLD_RELEASE)) {
    input_report_key(lpdev, INPUT_KEY_0, 0, true, K_FOREVER);
  }
}

static void longpress_cb(struct input_event* evt, void* user_data) {
  LOG_INF("%s: %d %d", __func__, evt->code, evt->value);
}

INPUT_CALLBACK_DEFINE(lpdev, longpress_cb, NULL);

int main(void) {
  if (!device_is_ready(lpdev)) {
    LOG_ERR("Device %s is not ready", lpdev->name);
    return -1;
  }

  gpio_init_callback(
      &pmic_cb, on_pmic_event,
      BIT(NPM13XX_EVENT_SHIPHOLD_PRESS) | BIT(NPM13XX_EVENT_SHIPHOLD_RELEASE));
  mfd_npm13xx_add_callback(pmic, &pmic_cb);

  while (1) {
    LOG_INF("Hello World! %s", CONFIG_BOARD);
    k_sleep(K_MSEC(1000));
  }
  return 0;
}