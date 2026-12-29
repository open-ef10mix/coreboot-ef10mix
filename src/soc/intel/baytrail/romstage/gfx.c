/* SPDX-License-Identifier: GPL-2.0-only */

#include <arch/cpu.h>
#include <device/pci_ops.h>
#include <option.h>
#include <soc/gfx.h>
#include <soc/pci_devs.h>
#include <soc/romstage.h>

static uint32_t get_gsm_size(void)
{
	const uint32_t val = get_uint_option("igd_dvmt_prealloc", GGC_GSM_SIZE_64MB);

	switch (val) {
	case GGC_GSM_SIZE_32MB:
		/* 32 MB GSM is unsupported below C0 stepping (0x30678). */
		if ((cpuid_eax(1) & 0x0f) < 8)
			return GGC_GSM_SIZE_64MB;
		return val;
	case GGC_GSM_SIZE_64MB:
	case GGC_GSM_SIZE_96MB:
	case GGC_GSM_SIZE_128MB:
	case GGC_GSM_SIZE_256MB:
	case GGC_GSM_SIZE_512MB:
		return val;
	default:
		return GGC_GSM_SIZE_64MB;
	}
}

static uint32_t get_gtt_size(void)
{
	const uint32_t val = get_uint_option("igd_gtt_size", GGC_GTT_SIZE_2MB);

	switch (val) {
	case GGC_GTT_SIZE_1MB:
	case GGC_GTT_SIZE_2MB:
		return val;
	default:
		return GGC_GTT_SIZE_2MB;
	}
}

static uint8_t get_aperture_size(void)
{
	const uint32_t val = get_uint_option("igd_aperture_size", APERTURE_SIZE_256MB);

	switch (val) {
	case APERTURE_SIZE_128MB:
	case APERTURE_SIZE_256MB:
	case APERTURE_SIZE_512MB:
		return val;
	default:
		return APERTURE_SIZE_256MB;
	}
}

void gfx_init(void)
{
	uint32_t ggc;
	uint8_t msac;
	const unsigned int gfx_dev = PCI_DEV(0, GFX_DEV, GFX_FUNC);

	/* Aperture, GTT, and GSM stolen sizes must be set before MRC runs. */
	ggc = pci_read_config32(gfx_dev, GGC);
	msac = pci_read_config8(gfx_dev, MSAC);

	ggc &= ~(GGC_GTT_SIZE_MASK | GGC_GSM_SIZE_MASK);
	ggc |= get_gtt_size() | get_gsm_size();
	ggc &= ~(GGC_VGA_DISABLE);

	msac &= ~(APERTURE_SIZE_MASK);
	msac |= get_aperture_size();

	pci_write_config32(gfx_dev, GGC, ggc);
	pci_write_config8(gfx_dev, MSAC, msac);
}
