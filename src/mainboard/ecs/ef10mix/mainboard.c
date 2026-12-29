/* SPDX-License-Identifier: GPL-2.0-only */

#include <device/device.h>
#include <device/mmio.h>
#include <soc/int15.h>
#include <soc/iomap.h>

/* Bay Trail ILB SERIRQ Control register (0xFED08010). */
#define ILB_SCNT_OFFSET		0x10
#define ILB_SCNT_EN		(1 << 7)
#define ILB_SCNT_MODE_CONT	(1 << 6)
#define ILB_SCNT_FPW_4CLKS	(0 << 0)
#define ILB_SCNT_SFSW_21FRAMES	(4 << 2)

static void mainboard_enable(struct device *dev)
{
	/* Enable LPC SERIRQ continuous mode so IT8528VG IRQ1/IRQ12 reach IOAPIC. */
	write8((void *)(ILB_BASE_ADDRESS + ILB_SCNT_OFFSET),
	       ILB_SCNT_EN | ILB_SCNT_MODE_CONT | ILB_SCNT_SFSW_21FRAMES |
	       ILB_SCNT_FPW_4CLKS);

	if (CONFIG(VGA_ROM_RUN))
		install_baytrail_vga_int15_handler();
}

struct chip_operations mainboard_ops = {
	.enable_dev = mainboard_enable,
};
