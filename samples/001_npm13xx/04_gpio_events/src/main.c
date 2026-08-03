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
  if (events & BIT(NPM13XX_EVENT_GPIO0_EDGE)) {
    LOG_INF("NPM13XX_EVENT_GPIO0_EDGE");
  }
  if (events & BIT(NPM13XX_EVENT_GPIO1_EDGE)) {
    LOG_INF("NPM13XX_EVENT_GPIO1_EDGE");
  }
  if (events & BIT(NPM13XX_EVENT_GPIO2_EDGE)) {
    LOG_INF("NPM13XX_EVENT_GPIO2_EDGE");
  }
  if (events & BIT(NPM13XX_EVENT_GPIO3_EDGE)) {
    LOG_INF("NPM13XX_EVENT_GPIO3_EDGE");
  }
}

int main() {
  int err;

  if (!device_is_ready(pmic)) {
    LOG_ERR("pmic device not ready.");
    return -1;
  }

  gpio_init_callback(
      &pmic_cb, on_pmic_event,
      BIT(NPM13XX_EVENT_GPIO0_EDGE) | BIT(NPM13XX_EVENT_GPIO1_EDGE) |
          BIT(NPM13XX_EVENT_GPIO2_EDGE) | BIT(NPM13XX_EVENT_GPIO3_EDGE)

  );

  err = mfd_npm13xx_add_callback(pmic, &pmic_cb);
  LOG_INF("pmic gpio events ready. (%d)", err);
  return 0;
}