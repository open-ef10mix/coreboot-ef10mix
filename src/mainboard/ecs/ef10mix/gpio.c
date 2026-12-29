/* SPDX-License-Identifier: GPL-2.0-only */

#include <soc/gpio.h>

/* NCORE GPIOs (EF10MIX schematics sheet 6) */
static const struct soc_gpio_map gpncore_gpio_map[] = {
	GPIO_FUNC2,	/* GPIO_S0_NC[00] - DDI0_HPD_N (HDMI) */
	GPIO_FUNC2,	/* GPIO_S0_NC[01] - DDI0_HDMI_SDA */
	GPIO_FUNC2,	/* GPIO_S0_NC[02] - DDI0_HDMI_SCL */
	GPIO_NC,	/* GPIO_S0_NC[03] */
	GPIO_NC,	/* GPIO_S0_NC[04] */
	GPIO_NC,	/* GPIO_S0_NC[05] */
	GPIO_FUNC2,	/* GPIO_S0_NC[06] - DDI1_HPD_N (RTD2132R) */
	GPIO_FUNC2,	/* GPIO_S0_NC[07] - DDI1_DDCDATA */
	GPIO_FUNC2,	/* GPIO_S0_NC[08] - DDI1_DDCCLK */
	GPIO_FUNC2,	/* GPIO_S0_NC[09] - DDI1_VDD_EN_SOC */
	GPIO_FUNC2,	/* GPIO_S0_NC[10] - DDI1_BKLT_EN_SOC */
	GPIO_FUNC2,	/* GPIO_S0_NC[11] - DDI1_BKLT_CTRL */
	GPIO_NC,	/* GPIO_S0_NC[12] */
	GPIO_INPUT,	/* GPIO_S0_NC[13] - strap */
	GPIO_NC,	/* GPIO_S0_NC[14] */
	GPIO_DEFAULT,	/* GPIO_S0_NC[15] */
	GPIO_DEFAULT,	/* GPIO_S0_NC[16] */
	GPIO_DEFAULT,	/* GPIO_S0_NC[17] */
	GPIO_DEFAULT,	/* GPIO_S0_NC[18] */
	GPIO_DEFAULT,	/* GPIO_S0_NC[19] */
	GPIO_DEFAULT,	/* GPIO_S0_NC[20] */
	GPIO_DEFAULT,	/* GPIO_S0_NC[21] */
	GPIO_DEFAULT,	/* GPIO_S0_NC[22] */
	GPIO_DEFAULT,	/* GPIO_S0_NC[23] */
	GPIO_NC,	/* GPIO_S0_NC[24] */
	GPIO_NC,	/* GPIO_S0_NC[25] */
	GPIO_NC,	/* GPIO_S0_NC[26] */
	GPIO_END
};

/* Match Bay Trail HDA pad reset state (0x2003ed00) with FUNC2 muxing. */
#define GPIO_HDA_FUNC2 \
	{ .use_sel   = GPIO_USE_MMIO, \
	  .pad_conf0 = PAD_FUNC2 | PAD_PULL_DOWN | PAD_PU_20K | \
		       (1 << 13) | PAD_CONFIG0_DEFAULT, \
	  .pad_conf1 = PAD_CONFIG1_DEFAULT, \
	  .pad_val   = PAD_VAL_INPUT }

/* SCORE GPIOs (EF10MIX schematics sheets 7 and 9) */
static const struct soc_gpio_map gpscore_gpio_map[] = {
	GPIO_ACPI_SCI,	/* GPIO_S0_SC[000] - RUNTIME_SCI_N_SOC (GPE 24) */
	GPIO_INPUT_PU,	/* GPIO_S0_SC[001] - QUICK_KEY_N */
	GPIO_FUNC1,	/* GPIO_S0_SC[002] - SATA_LED_N_SOC */
	GPIO_FUNC1,	/* GPIO_S0_SC[003] - PCIE_R_CLKREQ0_N (WLAN) */
	GPIO_FUNC1,	/* GPIO_S0_SC[004] - PCIE_R_CLKREQ1_N (LAN) */
	GPIO_NC,	/* GPIO_S0_SC[005] - PCIE_R_CLKREQ2_N */
	GPIO_NC,	/* GPIO_S0_SC[006] - PCIE_R_CLKREQ3_N */
	GPIO_NC,	/* GPIO_S0_SC[007] */
	GPIO_HDA_FUNC2,	/* GPIO_S0_SC[008] - AUD_LINK_RST_N */
	GPIO_HDA_FUNC2,	/* GPIO_S0_SC[009] - AUD_LINK_SYNC */
	GPIO_HDA_FUNC2,	/* GPIO_S0_SC[010] - AUD_LINK_BCLK */
	GPIO_HDA_FUNC2,	/* GPIO_S0_SC[011] - AUD_LINK_SDO */
	GPIO_HDA_FUNC2,	/* GPIO_S0_SC[012] - AUD_LINK_SDI0 */
	GPIO_NC,	/* GPIO_S0_SC[013] - HDA_SDI1 (unused) */
	GPIO_NC,	/* GPIO_S0_SC[014] - HDA_DOCKRST# (unused) */
	GPIO_NC,	/* GPIO_S0_SC[015] - HDA_DOCKEN# (unused) */
	GPIO_NC,	/* GPIO_S0_SC[016] */
	GPIO_NC,	/* GPIO_S0_SC[017] */
	GPIO_NC,	/* GPIO_S0_SC[018] */
	GPIO_NC,	/* GPIO_S0_SC[019] */
	GPIO_NC,	/* GPIO_S0_SC[020] */
	GPIO_NC,	/* GPIO_S0_SC[021] */
	GPIO_NC,	/* GPIO_S0_SC[022] */
	GPIO_NC,	/* GPIO_S0_SC[023] */
	GPIO_NC,	/* GPIO_S0_SC[024] */
	GPIO_NC,	/* GPIO_S0_SC[025] */
	GPIO_NC,	/* GPIO_S0_SC[026] */
	GPIO_NC,	/* GPIO_S0_SC[027] */
	GPIO_NC,	/* GPIO_S0_SC[028] */
	GPIO_NC,	/* GPIO_S0_SC[029] */
	GPIO_NC,	/* GPIO_S0_SC[030] */
	GPIO_NC,	/* GPIO_S0_SC[031] */
	GPIO_NC,	/* GPIO_S0_SC[032] */
	GPIO_NC,	/* GPIO_S0_SC[033] */
	GPIO_NC,	/* GPIO_S0_SC[034] */
	GPIO_NC,	/* GPIO_S0_SC[035] */
	GPIO_NC,	/* GPIO_S0_SC[036] */
	GPIO_NC,	/* GPIO_S0_SC[037] */
	GPIO_NC,	/* GPIO_S0_SC[038] */
	GPIO_NC,	/* GPIO_S0_SC[039] */
	GPIO_NC,	/* GPIO_S0_SC[040] */
	GPIO_NC,	/* GPIO_S0_SC[041] */
	GPIO_FUNC1,	/* GPIO_S0_SC[042] - ILB_LPC_AD[0] */
	GPIO_FUNC1,	/* GPIO_S0_SC[043] - ILB_LPC_AD[1] */
	GPIO_FUNC1,	/* GPIO_S0_SC[044] - ILB_LPC_AD[2] */
	GPIO_FUNC1,	/* GPIO_S0_SC[045] - ILB_LPC_AD[3] */
	GPIO_FUNC1,	/* GPIO_S0_SC[046] - ILB_LPC_FRAME# */
	GPIO_FUNC1,	/* GPIO_S0_SC[047] - ILB_LPC_CLK[0] */
	GPIO_FUNC1,	/* GPIO_S0_SC[048] - ILB_LPC_CLK[1] */
	GPIO_FUNC1,	/* GPIO_S0_SC[049] - ILB_LPC_CLKRUN# */
	GPIO_FUNC1,	/* GPIO_S0_SC[050] - ILB_LPC_SERIRQ */
	GPIO_FUNC1,	/* GPIO_S0_SC[051] - PCU_SMB_DATA */
	GPIO_FUNC1,	/* GPIO_S0_SC[052] - PCU_SMB_CLK */
	GPIO_FUNC1,	/* GPIO_S0_SC[053] - PCU_SMB_ALERT# */
	GPIO_FUNC1,	/* GPIO_S0_SC[054] - ILB_8254_SPKR */
	GPIO_INPUT,	/* GPIO_S0_SC[055] - TP_G_SENSOR (TP7) */
	GPIO_INPUT,	/* GPIO_S0_SC[056] - strap */
	GPIO_FUNC1,	/* GPIO_S0_SC[057] - DBG_UART3_TXD (TP1) */
	GPIO_INPUT,	/* GPIO_S0_SC[058] - GPIO_3G# */
	GPIO_INPUT,	/* GPIO_S0_SC[059] - GPIO_SC_1 */
	GPIO_INPUT,	/* GPIO_S0_SC[060] - GPIO_G-Sensor */
	GPIO_FUNC1,	/* GPIO_S0_SC[061] - DBG_UART3_RXD (TP6) */
	GPIO_DEFAULT,	/* GPIO_S0_SC[062] */
	GPIO_DEFAULT,	/* GPIO_S0_SC[063] - BIOS boot strap */
	GPIO_DEFAULT,	/* GPIO_S0_SC[064] */
	GPIO_DEFAULT,	/* GPIO_S0_SC[065] - ME_LOCK strap */
	GPIO_NC,	/* GPIO_S0_SC[066] */
	GPIO_NC,	/* GPIO_S0_SC[067] */
	GPIO_NC,	/* GPIO_S0_SC[068] */
	GPIO_NC,	/* GPIO_S0_SC[069] */
	GPIO_NC,	/* GPIO_S0_SC[070] */
	GPIO_NC,	/* GPIO_S0_SC[071] */
	GPIO_NC,	/* GPIO_S0_SC[072] */
	GPIO_NC,	/* GPIO_S0_SC[073] */
	GPIO_NC,	/* GPIO_S0_SC[074] */
	GPIO_NC,	/* GPIO_S0_SC[075] */
	GPIO_NC,	/* GPIO_S0_SC[076] */
	GPIO_NC,	/* GPIO_S0_SC[077] */
	GPIO_NC,	/* GPIO_S0_SC[078] */
	GPIO_NC,	/* GPIO_S0_SC[079] */
	GPIO_NC,	/* GPIO_S0_SC[080] */
	GPIO_NC,	/* GPIO_S0_SC[081] */
	GPIO_NC,	/* GPIO_S0_SC[082] */
	GPIO_NC,	/* GPIO_S0_SC[083] */
	GPIO_NC,	/* GPIO_S0_SC[084] */
	GPIO_NC,	/* GPIO_S0_SC[085] */
	GPIO_NC,	/* GPIO_S0_SC[086] */
	GPIO_NC,	/* GPIO_S0_SC[087] */
	GPIO_NC,	/* GPIO_S0_SC[088] */
	GPIO_NC,	/* GPIO_S0_SC[089] */
	GPIO_NC,	/* GPIO_S0_SC[090] */
	GPIO_NC,	/* GPIO_S0_SC[091] */
	GPIO_INPUT,	/* GPIO_S0_SC[092] - GPIO_LS */
	GPIO_NC,	/* GPIO_S0_SC[093] */
	GPIO_NC,	/* GPIO_S0_SC[094] */
	GPIO_NC,	/* GPIO_S0_SC[095] */
	GPIO_NC,	/* GPIO_S0_SC[096] */
	GPIO_NC,	/* GPIO_S0_SC[097] */
	GPIO_NC,	/* GPIO_S0_SC[098] */
	GPIO_NC,	/* GPIO_S0_SC[099] */
	GPIO_NC,	/* GPIO_S0_SC[100] */
	GPIO_NC,	/* GPIO_S0_SC[101] */
	GPIO_END
};

/* SSUS GPIOs (EF10MIX schematics sheets 8, 9, 27) */
static const struct soc_gpio_map gpssus_gpio_map[] = {
	GPIO_INPUT,			/* GPIO_S5[00] - Board ID */
	GPIO_INPUT,			/* GPIO_S5[01] - Board ID */
	GPIO_INPUT,			/* GPIO_S5[02] - Board ID */
	GPIO_INPUT,			/* GPIO_S5[03] - Board ID */
	GPIO_NC,			/* GPIO_S5[04] */
	GPIO_NC,			/* GPIO_S5[05] */
	GPIO_NC,			/* GPIO_S5[06] */
	GPIO_ACPI_SMI,			/* GPIO_S5[07] - EXTSMI#_SOC */
	GPIO_NC,			/* GPIO_S5[08] */
	GPIO_NC,			/* GPIO_S5[09] */
	GPIO_NC,			/* GPIO_S5[10] */
	GPIO_FUNC0,			/* GPIO_S5[11] - SUSPWRDNACK */
	GPIO_FUNC0,			/* GPIO_S5[12] - SUSCLK_NGFF */
	GPIO_FUNC0,			/* GPIO_S5[13] - SLP_SX */
	GPIO_NC,			/* GPIO_S5[14] */
	GPIO_FUNC0,			/* GPIO_S5[15] - PCIE_WAKE_N */
	GPIO_FUNC(0, PULL_UP, 20K),	/* GPIO_S5[16] - PMU_PWRBTN_N */
	GPIO_NC,			/* GPIO_S5[17] */
	GPIO_FUNC0,			/* GPIO_S5[18] - SUS_STAT_N */
	GPIO_FUNC0,			/* GPIO_S5[19] - USB_OC0# */
	GPIO_FUNC0,			/* GPIO_S5[20] - USB_OC1# */
	GPIO_NC,			/* GPIO_S5[21] */
	GPIO_NC,			/* GPIO_S5[22] */
	GPIO_NC,			/* GPIO_S5[23] */
	GPIO_NC,			/* GPIO_S5[24] */
	GPIO_NC,			/* GPIO_S5[25] */
	GPIO_NC,			/* GPIO_S5[26] */
	GPIO_NC,			/* GPIO_S5[27] */
	GPIO_NC,			/* GPIO_S5[28] */
	GPIO_NC,			/* GPIO_S5[29] */
	GPIO_NC,			/* GPIO_S5[30] */
	GPIO_NC,			/* GPIO_S5[31] */
	GPIO_OUT_HIGH,			/* GPIO_S5[32] - BT_RF_EN_SOC */
	GPIO_OUT_HIGH,			/* GPIO_S5[33] - WLAN_RF_EN_SOC */
	GPIO_OUT_HIGH,			/* GPIO_S5[34] - BT_EN_SOC */
	GPIO_OUT_HIGH,			/* GPIO_S5[35] - WEBCAM_EN_SOC */
	GPIO_NC,			/* GPIO_S5[36] */
	GPIO_NC,			/* GPIO_S5[37] */
	GPIO_NC,			/* GPIO_S5[38] */
	GPIO_NC,			/* GPIO_S5[39] */
	GPIO_NC,			/* GPIO_S5[40] */
	GPIO_NC,			/* GPIO_S5[41] */
	GPIO_NC,			/* GPIO_S5[42] */
	GPIO_NC,			/* GPIO_S5[43] */
	GPIO_END
};

static const u8 core_dedicated_irq[GPIO_MAX_DIRQS] = {};
static const u8 sus_dedicated_irq[GPIO_MAX_DIRQS] = {};

static struct soc_gpio_config gpio_config = {
	.ncore = gpncore_gpio_map,
	.score = gpscore_gpio_map,
	.ssus  = gpssus_gpio_map,
	.core_dirq = &core_dedicated_irq,
	.sus_dirq = &sus_dedicated_irq,
};

struct soc_gpio_config *mainboard_get_gpios(void)
{
	return &gpio_config;
}
