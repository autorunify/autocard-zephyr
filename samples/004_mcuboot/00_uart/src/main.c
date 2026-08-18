#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(main);

int main() {
  while (1) {
    LOG_INF("MCUBOOT DEMO 55555");
    k_sleep(K_MSEC(2000));
  }

  return 0;
}

// smpmgr --port /dev/tty.usbmodem11402 --baudrate 115200 image upload --slot 1 ./build/00_uart/zephyr/zephyr.signed.bin