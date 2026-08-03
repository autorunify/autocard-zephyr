#include <getopt.h>
#include <stdlib.h>
#include <zephyr/device.h>
#include <zephyr/drivers/regulator.h>
#include <zephyr/dt-bindings/regulator/npm13xx.h>
#include <zephyr/logging/log.h>

#define NPM13XX_NODE(name) DT_NODELABEL(npm1300_##name)

LOG_MODULE_REGISTER(main, CONFIG_LOG_DEFAULT_LEVEL);

const struct device* LDSW1 = DEVICE_DT_GET(NPM13XX_NODE(ldo1));

int main(void) {
  int err;
  int32_t cnt;

  if (!device_is_ready(LDSW1)) {
    LOG_ERR("LDSW1 device not ready.");
    return -1;
  }

  while (1) {
    if (regulator_is_enabled(LDSW1)) {
      err = regulator_disable(LDSW1);
      if (err) {
        LOG_ERR("disable LDSW1 failed. %d", err);
        return err;
      } else {
        LOG_INF("disable LDSW1");
      }
    } else {
      err = regulator_enable(LDSW1);
      if (err) {
        LOG_ERR("enable LDSW1 failed. %d", err);
        return err;
      } else {
        LOG_INF("enable LDSW1");
      }
    }

    k_sleep(K_MSEC(5000));
  }

  LOG_INF("LDSW1 output done!!!");

  return 0;
}
