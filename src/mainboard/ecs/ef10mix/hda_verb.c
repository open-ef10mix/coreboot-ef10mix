/* SPDX-License-Identifier: GPL-2.0-only */

#include <stddef.h>
#include <stdint.h>

const uint32_t *mainboard_get_hda_verb_table(size_t *size);

/* Extracted from stock EF10MIX BIOS DxePlatform (ALC283, subsys 1019:99fa). */
static const uint32_t alc283_verb_table[] = {
	0x10ec0283, /* vendor/device id */
	0x101999fa, /* subsystem id */
	0x00000013, /* 19 groups of 4 verbs */

	/* Pin widget 0x12 - internal mic */
	0x01271c30, 0x01271d01, 0x01271ea6, 0x01271f90,
	/* Pin widget 0x14 - internal speaker */
	0x01471c10, 0x01471d01, 0x01471e17, 0x01471f90,
	/* Pin widget 0x17 - unused */
	0x01771c00, 0x01771d00, 0x01771e00, 0x01771f40,
	/* Pin widget 0x18 - unused */
	0x01871cf0, 0x01871d11, 0x01871e11, 0x01871f41,
	/* Pin widget 0x19 - external mic */
	0x01971c40, 0x01971d30, 0x01971ea1, 0x01971f01,
	/* Pin widget 0x1a - unused */
	0x01a71cf0, 0x01a71d11, 0x01a71e11, 0x01a71f41,
	/* Pin widget 0x1b - unused */
	0x01b71cf0, 0x01b71d11, 0x01b71e11, 0x01b71f41,
	/* Pin widget 0x1d - unused */
	0x01d71c2d, 0x01d71d99, 0x01d71ef7, 0x01d71f40,
	/* Pin widget 0x1e - unused */
	0x01e71cf0, 0x01e71d11, 0x01e71e11, 0x01e71f41,
	/* Pin widget 0x21 - headphone out */
	0x02171c20, 0x02171d30, 0x02171e21, 0x02171f01,

	/* Realtek vendor coefficient setup */
	0x02050038, 0x0204a900, 0x02050010, 0x02040c20,
	0x02050019, 0x02041857, 0x0205001a, 0x02044001,
	0x0205001b, 0x0204140b, 0x02050025, 0x0204802a,
	0x02050045, 0x0204b029, 0x02050046, 0x02040004,
	0x02050043, 0x0204a614, 0x02050047, 0x02049470,
	0x02050013, 0x0204292f, 0x02050016, 0x02040050,
	0x05350000, 0x0534400a, 0x05350000, 0x0534400a,
	0x0535003e, 0x053406bb, 0x0545003e, 0x054406bb,

	/* Codec subsystem ID 0x101999fa */
	0x001720fa, 0x00172199, 0x00172219, 0x00172310,
};

const uint32_t *mainboard_get_hda_verb_table(size_t *size)
{
	*size = sizeof(alc283_verb_table);
	return alc283_verb_table;
}
