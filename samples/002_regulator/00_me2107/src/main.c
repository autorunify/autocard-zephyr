#include <zephyr/device.h>
#include <zephyr/drivers/regulator.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(main);

const struct device* me2107 = DEVICE_DT_GET(DT_NODELABEL(me2107_regulator));

int main(void) {
  if (!device_is_ready(me2107)) {
    LOG_ERR("ME2107 device not ready.");
    return -1;
  }

  int i = 0;

  while (1) {
    LOG_INF("Hello World! %s", CONFIG_BOARD);
    if (i % 2 == 0) {
      LOG_INF("ME2107 regulator enable");
      regulator_enable(me2107);
    } else {
      LOG_INF("ME2107 regulator disable");
      regulator_disable(me2107);
    }

    i++;
    k_sleep(K_MSEC(10000));
  }

  return 0;
}