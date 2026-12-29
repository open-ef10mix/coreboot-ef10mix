/* SPDX-License-Identifier: GPL-2.0-only */

#include <boot/coreboot_tables.h>
#include <drivers/option/cfr_frontend.h>
#include <soc/cfr.h>

static const struct sm_object bios_lock = SM_DECLARE_BOOL({
	.opt_name	= "bios_lock",
	.ui_name	= "BIOS Lock",
	.ui_helptext	= "Block OS writes to SPI flash via BCR_LE/EISS. Disable to allow internal flashrom updates.",
	.default_value	= false,
});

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
