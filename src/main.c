/*
 * Copyright (c) 2012-2014 Wind River Systems, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <errno.h>

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/drivers/clock_control/nrf_clock_control.h>

static struct onoff_client hfxo_cli;

static int hfxo_start(void)
{
	struct onoff_manager *clk_mgr;
	int err;
	int res;

	clk_mgr = z_nrf_clock_control_get_onoff(CLOCK_CONTROL_NRF_SUBSYS_HF);
	if (clk_mgr == NULL) {
		return -ENODEV;
	}

	sys_notify_init_spinwait(&hfxo_cli.notify);

	err = onoff_request(clk_mgr, &hfxo_cli);
	if (err < 0) {
		return err;
	}

	do {
		err = sys_notify_fetch_result(&hfxo_cli.notify, &res);
		if (err == 0) {
			return res;
		}
	} while (err == -EAGAIN);

	return err;
}

int main(void)
{
	int err;

	printk("Starting 32 MHz HFXO...\n");

	err = hfxo_start();
	if (err < 0) {
		printk("Failed to start 32 MHz HFXO: %d\n", err);
	} else {
		printk("32 MHz HFXO is running.\n");
	}

	while (1) {
		k_sleep(K_FOREVER);
	}
}
