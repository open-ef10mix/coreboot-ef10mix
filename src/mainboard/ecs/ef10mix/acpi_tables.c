/* SPDX-License-Identifier: GPL-2.0-only */

#include <acpi/acpi.h>
#include <acpi/acpi_gnvs.h>
#include <soc/acpi.h>
#include <soc/nvs.h>

void mainboard_fill_gnvs(struct global_nvs *gnvs)
{
	gnvs->tpmp = 0;
	gnvs->dpte = 0;
}

void mainboard_fill_fadt(acpi_fadt_t *fadt)
{
	fadt->preferred_pm_profile = PM_MOBILE;
	/* Match stock FADT flags (0x421). */
	fadt->flags &= ~(ACPI_FADT_PLATFORM_CLOCK | ACPI_FADT_C1_SUPPORTED |
			 ACPI_FADT_S4_RTC_WAKE | ACPI_FADT_SEALED_CASE);
}
