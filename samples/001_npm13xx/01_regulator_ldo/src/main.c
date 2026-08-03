#include <getopt.h>
#include <stdlib.h>
#include <zephyr/device.h>
#include <zephyr/drivers/regulator.h>
#include <zephyr/dt-bindings/regulator/npm13xx.h>
#include <zephyr/logging/log.h>

#define NPM13XX_NODE(name) DT_NODELABEL(npm1300_##name)

LOG_MODULE_REGISTER(main, CONFIG_LOG_DEFAULT_LEVEL);

const struct device* LDO1 = DEVICE_DT_GET(NPM13XX_NODE(ldo1));

int main(void) {
  int err;
  int32_t volt_uv;

  if (!device_is_ready(LDO1)) {
    LOG_ERR("LDO1 device not ready.");
    return -1;
  }

  if (!regulator_is_enabled(LDO1)) {
    LOG_INF("LDO1 is not enabled.");

    err = regulator_enable(LDO1);
    if (err) {
      LOG_ERR("enable LDO1 failed. %d", err);
      return err;
    }
  }

  err = regulator_get_voltage(LDO1, &volt_uv);
  if (err) {
    LOG_ERR("get LDO1 voltage failed. %d", err);
    return err;
  }

  LOG_INF("LDO1 output (%d) uV (regulator-init-microvolt)", volt_uv);
  k_sleep(K_MSEC(5000));

  unsigned int volt_cnt = regulator_count_voltages(LDO1);
  for (size_t i = 0; i < volt_cnt; i++) {
    regulator_list_voltage(LDO1, i, &volt_uv);

    err = regulator_set_voltage(LDO1, volt_uv, volt_uv);
    if (err) {
      LOG_ERR("set LDO1 voltage failed. %d", err);
      return err;
    }

    LOG_INF("LDO1 output (%d) uV", volt_uv);
    k_sleep(K_MSEC(5000));
  }

  LOG_INF("LDO1 output done!!!");

  return 0;
}
