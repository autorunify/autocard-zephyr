#include <getopt.h>
#include <stdlib.h>
#include <zephyr/device.h>
#include <zephyr/drivers/led.h>
#include <zephyr/logging/log.h>

#define NPM13XX_NODE(name) DT_NODELABEL(npm1300_##name)

LOG_MODULE_REGISTER(main, CONFIG_LOG_DEFAULT_LEVEL);

const struct device* leds = DEVICE_DT_GET(NPM13XX_NODE(leds));

int main(void) {
  int err;
  int32_t cnt = 0;

  if (!device_is_ready(leds)) {
    LOG_ERR("leds device not ready.");
    return -1;
  }

  while (cnt < 20) {
    if (cnt % 2) {
      err = led_off(leds, 0);
      LOG_INF("led0 off");
    } else {
      err = led_on(leds, 0);
      LOG_INF("led0 on");
    }

    cnt++;
    k_sleep(K_MSEC(5000));
  }

  LOG_INF("leds output done!!!");

  return 0;
}
