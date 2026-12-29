/* SPDX-License-Identifier: GPL-2.0-only */

#include <arch/cpu.h>
#include <arch/io.h>
#include <boot/coreboot_tables.h>
#include <boot_device.h>
#include <commonlib/helpers.h>
#include <cpu/x86/msr.h>
#include <delay.h>
#include <device/mmio.h>
#include <device/pci_def.h>
#include <device/pci_ops.h>
#include <device/smbus_host.h>
#include <drivers/option/cfr_frontend.h>
#include <soc/cfr.h>
#include <soc/pci_devs.h>
#include <spi_flash.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <version.h>

#define SMFI_CMD_BASE		0xe00
#define SMFI_CMD_CMD		(SMFI_CMD_BASE + 0x00)
#define SMFI_CMD_RES		(SMFI_CMD_BASE + 0x01)
#define SMFI_CMD_DATA		(SMFI_CMD_BASE + 0x02)
#define SMFI_CMD_VERSION	3
#define SMFI_RES_OK		0

#define TXE_REGION_OFFSET	0x3000
#define TXE_REGION_SIZE		0x3fd000

#define AHCI_PI			0x0c
#define AHCI_PORT_BASE(p)	(0x100 + (p) * 0x80)
#define AHCI_PxCLB		0x00
#define AHCI_PxCLBU		0x04
#define AHCI_PxFB		0x08
#define AHCI_PxFBU		0x0c
#define AHCI_PxIS		0x10
#define AHCI_PxIE		0x14
#define AHCI_PxCMD		0x18
#define AHCI_PxTFD		0x20
#define AHCI_PxSSTS		0x28
#define AHCI_PxSERR		0x30
#define AHCI_PxCI		0x38

static void trim_spaces(char *s)
{
	size_t len = strlen(s);
	size_t start = 0;

	while (len > 0 && (s[len - 1] == ' ' || s[len - 1] == '\t'))
		s[--len] = '\0';
	while (s[start] == ' ' || s[start] == '\t')
		start++;
	if (start > 0)
		memmove(s, s + start, len - start + 1);
}

static void update_coreboot_ver(struct sm_object *new)
{
	static char buf[64];

	snprintf(buf, sizeof(buf), "%s (%s)", coreboot_version, coreboot_build);
	new->sm_varchar.default_value = buf;
}

static void update_ec_version(struct sm_object *new)
{
	static char buf[64];
	int timeout;

	for (timeout = 1000; timeout > 0 && inb(SMFI_CMD_CMD) != 0; timeout--)
		udelay(100);
	if (timeout == 0) {
		new->sm_varchar.default_value = "Unavailable";
		return;
	}

	outb(SMFI_CMD_VERSION, SMFI_CMD_CMD);
	for (timeout = 2000; timeout > 0 && inb(SMFI_CMD_CMD) != 0; timeout--)
		udelay(100);
	if (timeout == 0 || inb(SMFI_CMD_RES) != SMFI_RES_OK) {
		new->sm_varchar.default_value = "Unavailable";
		return;
	}

	for (size_t i = 0; i < sizeof(buf) - 1; i++) {
		uint8_t ch = inb(SMFI_CMD_DATA + i);
		if (ch == '\0' || ch == 0xff) {
			buf[i] = '\0';
			break;
		}
		buf[i] = (char)ch;
	}
	buf[sizeof(buf) - 1] = '\0';
	new->sm_varchar.default_value = buf[0] ? buf : "Unknown";
}

static void update_txe_version(struct sm_object *new)
{
	static char buf[32];
	const struct region_device *rdev = boot_device_rw();
	uint8_t fpt_hdr[16];
	uint32_t nent;

	new->sm_varchar.default_value = "Unknown";
	if (!rdev)
		return;
	if (rdev_readat(rdev, fpt_hdr, TXE_REGION_OFFSET + 0x10, sizeof(fpt_hdr)) != sizeof(fpt_hdr))
		return;
	if (memcmp(fpt_hdr, "$FPT", 4) != 0)
		return;

	memcpy(&nent, fpt_hdr + 4, sizeof(nent));
	if (nent == 0 || nent > 64)
		return;

	for (uint32_t i = 0; i < nent; i++) {
		uint8_t ent[32];
		uint32_t off;
		uint8_t mn2[16];
		uint16_t ver[4];

		if (rdev_readat(rdev, ent, TXE_REGION_OFFSET + 0x30 + i * 32, sizeof(ent)) != sizeof(ent))
			break;
		if (memcmp(ent, "FTPR", 4) != 0)
			continue;

		memcpy(&off, ent + 8, sizeof(off));
		if (off >= TXE_REGION_SIZE - 0x40)
			break;
		if (rdev_readat(rdev, mn2, TXE_REGION_OFFSET + off + 0x1c, sizeof(mn2)) != sizeof(mn2))
			break;
		if (memcmp(mn2, "$MN2", 4) != 0)
			break;

		memcpy(ver, mn2 + 8, sizeof(ver));
		snprintf(buf, sizeof(buf), "%u.%u.%u.%u", ver[0], ver[1], ver[2], ver[3]);
		new->sm_varchar.default_value = buf;
		return;
	}
}

static void update_cpu_brand(struct sm_object *new)
{
	static char buf[49];
	uint32_t *words = (uint32_t *)buf;

	if (cpuid_eax(0x80000000) < 0x80000004) {
		new->sm_varchar.default_value = "Unknown";
		return;
	}

	for (uint32_t i = 0; i < 3; i++) {
		struct cpuid_result res = cpuid(0x80000002 + i);
		words[i * 4 + 0] = res.eax;
		words[i * 4 + 1] = res.ebx;
		words[i * 4 + 2] = res.ecx;
		words[i * 4 + 3] = res.edx;
	}
	buf[48] = '\0';
	trim_spaces(buf);
	new->sm_varchar.default_value = buf;
}

static void update_cpu_ucode(struct sm_object *new)
{
	static char buf[40];
	msr_t msr = { 0 };
	uint32_t sig = cpuid_eax(1);

	wrmsr(0x8b, msr);
	cpuid(1);
	msr = rdmsr(0x8b);
	snprintf(buf, sizeof(buf), "0x%x / ucode 0x%x", sig, msr.hi);
	new->sm_varchar.default_value = buf;
}

static uint32_t snap_ddr3_mts(uint32_t raw_mts)
{
	static const uint16_t bins[] = { 800, 1066, 1333, 1600, 1866, 2133 };

	for (size_t i = 0; i < ARRAY_SIZE(bins); i++) {
		if (raw_mts <= (uint32_t)bins[i] + 25)
			return bins[i];
	}
	return raw_mts;
}

static void update_memory_info(struct sm_object *new)
{
	static char buf[80];
	struct device *smbus_dev = pcidev_on_root(SMBUS_DEV, SMBUS_FUNC);
	uintptr_t smbus_base = smbus_dev ? (pci_read_config32(smbus_dev, PCI_BASE_ADDRESS_4) & ~0x1U) : 0;
	uint32_t total_mb = 0;
	uint32_t speed_mts = 0;
	uint8_t dimms = 0;
	char part[19] = { 0 };

	if (!smbus_base)
		smbus_base = CONFIG_FIXED_SMBUS_IO_BASE;

	for (uint8_t addr = 0x50; addr <= 0x51; addr++) {
		int b2 = do_smbus_read_byte(smbus_base, addr, 2);
		int b4, b7, b8, b10, b11, b12, b34;
		uint32_t density_mb, dev_width, bus_width, ranks, dimm_mb;

		if (b2 != 0x0b)
			continue;

		b4 = do_smbus_read_byte(smbus_base, addr, 4);
		b7 = do_smbus_read_byte(smbus_base, addr, 7);
		b8 = do_smbus_read_byte(smbus_base, addr, 8);
		b10 = do_smbus_read_byte(smbus_base, addr, 10);
		b11 = do_smbus_read_byte(smbus_base, addr, 11);
		b12 = do_smbus_read_byte(smbus_base, addr, 12);
		b34 = do_smbus_read_byte(smbus_base, addr, 34);
		if (b4 < 0 || b7 < 0 || b8 < 0 || b10 < 0 || b11 <= 0 || b12 <= 0)
			continue;

		density_mb = (256U << (b4 & 0xf)) / 8U;
		dev_width = 4U << (b7 & 0x7);
		ranks = ((b7 >> 3) & 0x7) + 1U;
		bus_width = 8U << (b8 & 0x7);
		dimm_mb = density_mb * (bus_width / dev_width) * ranks;
		total_mb += dimm_mb;
		dimms++;

		{
			int32_t tck_ps = b12 * (b10 * 1000 / b11) + (b34 >= 0 ? (int8_t)b34 : 0);
			if (tck_ps > 0) {
				uint32_t mts = snap_ddr3_mts(2000000U / (uint32_t)tck_ps);
				if (!speed_mts || mts < speed_mts)
					speed_mts = mts;
			}
		}

		if (dimms == 1) {
			for (size_t i = 0; i < 18; i++) {
				int ch = do_smbus_read_byte(smbus_base, addr, 128 + i);
				part[i] = (ch >= 0x20 && ch < 0x7f) ? (char)ch : ' ';
			}
			part[18] = '\0';
			trim_spaces(part);
		}
	}

	if (!total_mb) {
		new->sm_varchar.default_value = "Unknown";
		return;
	}

	if (dimms == 1 && part[0])
		snprintf(buf, sizeof(buf), "%u MB DDR3-%u (%s)", total_mb, speed_mts, part);
	else
		snprintf(buf, sizeof(buf), "%u MB DDR3-%u (%u DIMMs)", total_mb, speed_mts, dimms);
	new->sm_varchar.default_value = buf;
}

static const char *spi_vendor_name(uint8_t vendor)
{
	switch (vendor) {
	case 0xef: return "Winbond";
	case 0xc2: return "Macronix";
	case 0xc8: return "GigaDevice";
	case 0x20: return "Micron";
	case 0x01: return "Spansion";
	case 0x1c: return "Eon";
	case 0x9d: return "ISSI";
	case 0xbf: return "SST";
	default:   return "SPI";
	}
}

static const char *spi_part_name(uint8_t vendor, uint16_t model)
{
	if (vendor == 0xef) {
		switch (model) {
		case 0x6017: return "W25Q64FW";
		case 0x4017: return "W25Q64JV";
		case 0x6018: return "W25Q128FW";
		case 0x4018: return "W25Q128JV";
		}
	}
	return NULL;
}

static void update_spi_flash(struct sm_object *new)
{
	static char buf[64];
	const struct spi_flash *flash = boot_device_spi_flash();
	const char *part;

	if (!flash) {
		new->sm_varchar.default_value = "Unknown";
		return;
	}

	part = spi_part_name(flash->vendor, flash->model);
	if (part) {
		snprintf(buf, sizeof(buf), "%s %s (%u MB)",
			 spi_vendor_name(flash->vendor), part, flash->size / MiB);
	} else {
		snprintf(buf, sizeof(buf), "%s %02x:%04x (%u MB)",
			 spi_vendor_name(flash->vendor), flash->vendor,
			 flash->model, flash->size / MiB);
	}
	new->sm_varchar.default_value = buf;
}

static uint8_t ahci_cmd_list[1024] __aligned(1024);
static uint8_t ahci_fis_rx[256] __aligned(256);
static uint8_t ahci_cmd_tbl[256] __aligned(128);
static uint16_t ahci_id_buf[256] __aligned(16);

static bool ahci_port_stop(u8 *port)
{
	u32 cmd = read32(port + AHCI_PxCMD);
	int timeout;

	cmd &= ~((1U << 0) | (1U << 4));
	write32(port + AHCI_PxCMD, cmd);
	for (timeout = 500; timeout > 0; timeout--) {
		if (!(read32(port + AHCI_PxCMD) & ((1U << 15) | (1U << 14))))
			return true;
		mdelay(1);
	}
	return false;
}

static void query_sata_port(unsigned int port_idx, char *buf, size_t buf_sz, bool *present)
{
	struct device *dev = pcidev_on_root(SATA_DEV, SATA_FUNC);
	u8 *abar, *port;
	u32 pi, orig_clb, orig_clbu, orig_fb, orig_fbu, orig_ie, orig_cmd;
	u32 *hdr = (u32 *)ahci_cmd_list;
	u32 *prdt = (u32 *)(ahci_cmd_tbl + 0x80);
	u8 *fis = ahci_cmd_tbl;
	char model[41];
	uint64_t sectors;
	int timeout;

	*present = false;
	if (!dev) {
		snprintf(buf, buf_sz, "None");
		return;
	}
	if (!(pci_read_config16(dev, 0x90) & 0x60)) {
		*present = (port_idx == 0);
		snprintf(buf, buf_sz, "IDE mode");
		return;
	}

	abar = (u8 *)(uintptr_t)(pci_read_config32(dev, PCI_BASE_ADDRESS_5) & ~0xfU);
	if (!abar) {
		snprintf(buf, buf_sz, "Unavailable");
		return;
	}

	pi = read32(abar + AHCI_PI);
	if (!(pi & (1U << port_idx))) {
		snprintf(buf, buf_sz, "Disabled");
		return;
	}
	*present = true;

	port = abar + AHCI_PORT_BASE(port_idx);
	if ((read32(port + AHCI_PxSSTS) & 0x0f) != 0x03) {
		snprintf(buf, buf_sz, "Not connected");
		return;
	}

	orig_clb = read32(port + AHCI_PxCLB);
	orig_clbu = read32(port + AHCI_PxCLBU);
	orig_fb = read32(port + AHCI_PxFB);
	orig_fbu = read32(port + AHCI_PxFBU);
	orig_ie = read32(port + AHCI_PxIE);
	orig_cmd = read32(port + AHCI_PxCMD);

	if (!ahci_port_stop(port)) {
		snprintf(buf, buf_sz, "Busy");
		return;
	}

	memset(ahci_cmd_list, 0, sizeof(ahci_cmd_list));
	memset(ahci_fis_rx, 0, sizeof(ahci_fis_rx));
	memset(ahci_cmd_tbl, 0, sizeof(ahci_cmd_tbl));
	memset(ahci_id_buf, 0, sizeof(ahci_id_buf));

	/* Build H2D FIS for IDENTIFY DEVICE (0xEC) in command slot 0. */
	fis[0] = 0x27;
	fis[1] = 0x80;
	fis[2] = 0xec;

	prdt[0] = (uintptr_t)ahci_id_buf;
	prdt[1] = 0;
	prdt[2] = 0;
	prdt[3] = sizeof(ahci_id_buf) - 1;

	hdr[0] = (1U << 16) | 5U;
	hdr[1] = 0;
	hdr[2] = (uintptr_t)ahci_cmd_tbl;
	hdr[3] = 0;

	write32(port + AHCI_PxCLB, (uintptr_t)ahci_cmd_list);
	write32(port + AHCI_PxCLBU, 0);
	write32(port + AHCI_PxFB, (uintptr_t)ahci_fis_rx);
	write32(port + AHCI_PxFBU, 0);
	write32(port + AHCI_PxIE, 0);
	write32(port + AHCI_PxSERR, ~0U);
	write32(port + AHCI_PxIS, ~0U);

	write32(port + AHCI_PxCMD, (orig_cmd & ~((1U << 0) | (1U << 4))) | (1U << 4));
	for (timeout = 500; timeout > 0; timeout--) {
		if (!(read32(port + AHCI_PxTFD) & 0x88))
			break;
		mdelay(1);
	}
	if (timeout == 0) {
		snprintf(buf, buf_sz, "Timeout");
		goto restore;
	}

	write32(port + AHCI_PxCMD, read32(port + AHCI_PxCMD) | (1U << 0));
	write32(port + AHCI_PxCI, 1U);

	for (timeout = 2000; timeout > 0; timeout--) {
		if (!(read32(port + AHCI_PxCI) & 1U))
			break;
		if (read32(port + AHCI_PxIS) & (1U << 30))
			break;
		mdelay(1);
	}
	if (timeout == 0 || (read32(port + AHCI_PxIS) & (1U << 30))) {
		snprintf(buf, buf_sz, "Identify failed");
		goto restore;
	}

	for (size_t i = 0; i < 20; i++) {
		uint16_t w = ahci_id_buf[27 + i];
		model[i * 2] = (char)(w >> 8);
		model[i * 2 + 1] = (char)(w & 0xff);
	}
	model[40] = '\0';
	trim_spaces(model);

	sectors = ((uint64_t)ahci_id_buf[103] << 48) |
		  ((uint64_t)ahci_id_buf[102] << 32) |
		  ((uint64_t)ahci_id_buf[101] << 16) |
		  ((uint64_t)ahci_id_buf[100]);
	if (!sectors)
		sectors = ((uint64_t)ahci_id_buf[61] << 16) | ahci_id_buf[60];

	if (sectors > 0) {
		uint64_t gb = (sectors * 512ULL) / 1000000000ULL;
		snprintf(buf, buf_sz, "%s (%llu GB)", model[0] ? model : "SATA Drive",
			 (unsigned long long)gb);
	} else {
		snprintf(buf, buf_sz, "%s", model[0] ? model : "SATA Drive");
	}

restore:
	ahci_port_stop(port);
	write32(port + AHCI_PxIS, ~0U);
	write32(port + AHCI_PxSERR, ~0U);
	write32(port + AHCI_PxCLB, orig_clb);
	write32(port + AHCI_PxCLBU, orig_clbu);
	write32(port + AHCI_PxFB, orig_fb);
	write32(port + AHCI_PxFBU, orig_fbu);
	write32(port + AHCI_PxIE, orig_ie);
	write32(port + AHCI_PxCMD, orig_cmd);
}

static void update_sata_port0(struct sm_object *new)
{
	static char buf[64];
	bool present;

	query_sata_port(0, buf, sizeof(buf), &present);
	if (!present)
		new->sm_varchar.flags |= CFR_OPTFLAG_SUPPRESS;
	new->sm_varchar.default_value = buf;
}

static void update_sata_port1(struct sm_object *new)
{
	static char buf[64];
	bool present;

	query_sata_port(1, buf, sizeof(buf), &present);
	if (!present)
		new->sm_varchar.flags |= CFR_OPTFLAG_SUPPRESS;
	new->sm_varchar.default_value = buf;
}

static const struct sm_object info_machine = SM_DECLARE_VARCHAR({
	.flags		= CFR_OPTFLAG_READONLY | CFR_OPTFLAG_VOLATILE,
	.opt_name	= "info_machine",
	.ui_name	= "Machine",
	.default_value	= CONFIG_MAINBOARD_SMBIOS_PRODUCT_NAME,
});

static const struct sm_object info_board = SM_DECLARE_VARCHAR({
	.flags		= CFR_OPTFLAG_READONLY | CFR_OPTFLAG_VOLATILE,
	.opt_name	= "info_board",
	.ui_name	= "Mainboard",
	.default_value	= CONFIG_MAINBOARD_VENDOR " " CONFIG_MAINBOARD_PART_NUMBER,
});

static const struct sm_object info_coreboot = SM_DECLARE_VARCHAR({
	.flags		= CFR_OPTFLAG_READONLY | CFR_OPTFLAG_VOLATILE,
	.opt_name	= "info_coreboot",
	.ui_name	= "coreboot Version",
}, WITH_CALLBACK(update_coreboot_ver));

static const struct sm_object info_ec = SM_DECLARE_VARCHAR({
	.flags		= CFR_OPTFLAG_READONLY | CFR_OPTFLAG_VOLATILE,
	.opt_name	= "info_ec",
	.ui_name	= "EC Version",
}, WITH_CALLBACK(update_ec_version));

static const struct sm_object info_txe = SM_DECLARE_VARCHAR({
	.flags		= CFR_OPTFLAG_READONLY | CFR_OPTFLAG_VOLATILE,
	.opt_name	= "info_txe",
	.ui_name	= "TXE Version",
}, WITH_CALLBACK(update_txe_version));

static const struct sm_object info_cpu = SM_DECLARE_VARCHAR({
	.flags		= CFR_OPTFLAG_READONLY | CFR_OPTFLAG_VOLATILE,
	.opt_name	= "info_cpu",
	.ui_name	= "Processor",
}, WITH_CALLBACK(update_cpu_brand));

static const struct sm_object info_cpu_ucode = SM_DECLARE_VARCHAR({
	.flags		= CFR_OPTFLAG_READONLY | CFR_OPTFLAG_VOLATILE,
	.opt_name	= "info_cpu_ucode",
	.ui_name	= "CPUID / Microcode",
}, WITH_CALLBACK(update_cpu_ucode));

static const struct sm_object info_memory = SM_DECLARE_VARCHAR({
	.flags		= CFR_OPTFLAG_READONLY | CFR_OPTFLAG_VOLATILE,
	.opt_name	= "info_memory",
	.ui_name	= "Memory",
}, WITH_CALLBACK(update_memory_info));

static const struct sm_object info_spi = SM_DECLARE_VARCHAR({
	.flags		= CFR_OPTFLAG_READONLY | CFR_OPTFLAG_VOLATILE,
	.opt_name	= "info_spi",
	.ui_name	= "SPI Flash",
}, WITH_CALLBACK(update_spi_flash));

static const struct sm_object info_sata0 = SM_DECLARE_VARCHAR({
	.flags		= CFR_OPTFLAG_READONLY | CFR_OPTFLAG_VOLATILE,
	.opt_name	= "info_sata0",
	.ui_name	= "SATA Port 0",
}, WITH_CALLBACK(update_sata_port0));

static const struct sm_object info_sata1 = SM_DECLARE_VARCHAR({
	.flags		= CFR_OPTFLAG_READONLY | CFR_OPTFLAG_VOLATILE,
	.opt_name	= "info_sata1",
	.ui_name	= "SATA Port 1",
}, WITH_CALLBACK(update_sata_port1));

static const struct sm_object boot_display = SM_DECLARE_ENUM({
	.opt_name	= "boot_display",
	.ui_name	= "Primary Boot Display",
	.ui_helptext	= "Select preferred pre-OS display output (requires reboot).",
	.default_value	= 0,
	.values		= (const struct sm_enum_value[]) {
				{ "HDMI First",		0 },
				{ "Internal eDP First",	1 },
				SM_ENUM_VALUE_END },
});

static const struct sm_object bios_lock = SM_DECLARE_BOOL({
	.opt_name	= "bios_lock",
	.ui_name	= "BIOS Lock",
	.ui_helptext	= "Block OS writes to SPI flash via BCR_LE/EISS. Disable to allow internal flashrom updates.",
	.default_value	= false,
});

static struct sm_obj_form sysinfo_group = {
	.ui_name = "System Information",
	.obj_list = (const struct sm_object *[]) {
		&info_machine,
		&info_board,
		&info_coreboot,
		&info_ec,
		&info_txe,
		&info_cpu,
		&info_cpu_ucode,
		&info_memory,
		&info_spi,
		&info_sata0,
		&info_sata1,
		NULL
	},
};

static struct sm_obj_form cpu_group = {
	.ui_name = "CPU",
	.obj_list = (const struct sm_object *[]) {
		&vmx_enable,
		NULL
	},
};

static struct sm_obj_form storage_group = {
	.ui_name = "Storage",
	.obj_list = (const struct sm_object *[]) {
		&sata_ahci,
		&ide_legacy_combined,
		NULL
	},
};

static struct sm_obj_form graphics_group = {
	.ui_name = "Graphics",
	.obj_list = (const struct sm_object *[]) {
		&boot_display,
		&igd_dvmt,
		&igd_gtt_size,
		&igd_aperture,
		NULL
	},
};

static struct sm_obj_form security_group = {
	.ui_name = "Security",
	.obj_list = (const struct sm_object *[]) {
		&bios_lock,
		NULL
	},
};

static struct sm_obj_form *sm_root[] = {
	&sysinfo_group,
	&cpu_group,
	&storage_group,
	&graphics_group,
	&security_group,
	NULL
};

void mb_cfr_setup_menu(struct lb_cfr *cfr_root)
{
	cfr_write_setup_menu(cfr_root, sm_root);
}
