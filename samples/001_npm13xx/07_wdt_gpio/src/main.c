#include <zephyr/device.h>
#include <zephyr/drivers/hwinfo.h>
#include <zephyr/drivers/watchdog.h>
#include <zephyr/logging/log.h>

#define NPM13XX_NODE(name) DT_NODELABEL(npm1300_##name)

LOG_MODULE_REGISTER(main);

static const struct device* wdt = DEVICE_DT_GET(NPM13XX_NODE(wdt));

void show_reset_cause() {
  int32_t ret;
  uint32_t supported;
  uint32_t reset_cause;

  hwinfo_get_reset_cause(&reset_cause);
  hwinfo_get_supported_reset_cause((uint32_t*)&supported);

  LOG_WRN("RESET CAUSE 0x%08X 0x%08X", reset_cause, supported);
}

int main() {
  if (!device_is_ready(wdt)) {
    LOG_ERR("WDT device not ready.");
    return -1;
  }

  show_reset_cause();

  static const struct wdt_timeout_cfg wdt_cfg = {
      .window = {.min = 0, .max = 5000},
      .callback = NULL,
      .flags = WDT_FLAG_RESET_CPU_CORE};

  wdt_install_timeout(wdt, &wdt_cfg);
  wdt_setup(wdt, 0);

  int i = 0;

  while (i < 10) {
    LOG_INF("hello world");
    wdt_feed(wdt, 0);
    k_sleep(K_MSEC(2000));
    i++;
  }
  return 0;
}