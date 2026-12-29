/* SPDX-License-Identifier: GPL-2.0-only */

#ifndef _BAYTRAIL_CFR_H_
#define _BAYTRAIL_CFR_H_

#include <drivers/option/cfr_frontend.h>
#include <soc/gfx.h>

static const struct sm_object vmx_enable = SM_DECLARE_BOOL({
	.opt_name	= "vmx",
	.ui_name	= "Intel VT-x",
	.ui_helptext	= "Enable Intel VT-x hardware virtualization (VMX).",
	.default_value	= CONFIG(ENABLE_VMX),
});

static const struct sm_object sata_ahci = SM_DECLARE_ENUM({
	.opt_name	= "sata_ahci",
	.ui_name	= "SATA Mode",
	.ui_helptext	= "Select AHCI or IDE mode. Changing this may prevent an installed OS from booting.",
	.default_value	= 1,
	.values		= (const struct sm_enum_value[]) {
				{ "IDE",	0 },
				{ "AHCI",	1 },
				SM_ENUM_VALUE_END },
});

static const struct sm_object ide_legacy_combined = SM_DECLARE_ENUM({
	.opt_name	= "ide_legacy_combined",
	.ui_name	= "IDE Decode Mode",
	.ui_helptext	= "Select native PCI or legacy IDE decoding when SATA Mode is set to IDE.",
	.default_value	= 0,
	.values		= (const struct sm_enum_value[]) {
				{ "Native",	0 },
				{ "Legacy",	1 },
				SM_ENUM_VALUE_END },
}, WITH_DEP_VALUES(&sata_ahci, 0));

static const struct sm_object igd_dvmt = SM_DECLARE_ENUM({
	.opt_name	= "igd_dvmt_prealloc",
	.ui_name	= "IGD DVMT Pre-Allocated",
	.ui_helptext	= "Stolen system memory size for Valleyview graphics (32 MB requires C0 stepping).",
	.default_value	= GGC_GSM_SIZE_64MB,
	.values		= (const struct sm_enum_value[]) {
				{ "32 MB",	GGC_GSM_SIZE_32MB },
				{ "64 MB",	GGC_GSM_SIZE_64MB },
				{ "96 MB",	GGC_GSM_SIZE_96MB },
				{ "128 MB",	GGC_GSM_SIZE_128MB },
				{ "256 MB",	GGC_GSM_SIZE_256MB },
				{ "512 MB",	GGC_GSM_SIZE_512MB },
				SM_ENUM_VALUE_END },
});

static const struct sm_object igd_gtt_size = SM_DECLARE_ENUM({
	.opt_name	= "igd_gtt_size",
	.ui_name	= "IGD GTT Size",
	.ui_helptext	= "Graphics Translation Table stolen memory size.",
	.default_value	= GGC_GTT_SIZE_2MB,
	.values		= (const struct sm_enum_value[]) {
				{ "1 MB",	GGC_GTT_SIZE_1MB },
				{ "2 MB",	GGC_GTT_SIZE_2MB },
				SM_ENUM_VALUE_END },
});

static const struct sm_object igd_aperture = SM_DECLARE_ENUM({
	.opt_name	= "igd_aperture_size",
	.ui_name	= "IGD Aperture Size",
	.ui_helptext	= "Select the graphics aperture window size.",
	.default_value	= APERTURE_SIZE_256MB,
	.values		= (const struct sm_enum_value[]) {
				{ "128 MB",	APERTURE_SIZE_128MB },
				{ "256 MB",	APERTURE_SIZE_256MB },
				{ "512 MB",	APERTURE_SIZE_512MB },
				SM_ENUM_VALUE_END },
});

#endif /* _BAYTRAIL_CFR_H_ */
