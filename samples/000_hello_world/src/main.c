/*
 * Copyright (c) 2012-2014 Wind River Systems, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdio.h>
#include <zephyr/kernel.h>

int main(void) {
  int i = 0;

  while (1){
    printk("Hello World! %s %d\n", CONFIG_BOARD_TARGET, i);
    k_msleep(1000);
    i++;
  }

  return 0;
}
