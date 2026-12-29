## SPDX-License-Identifier: GPL-2.0-only

ramstage-y += irqroute.c gpio.c hda_verb.c
ramstage-$(CONFIG_DRIVERS_OPTION_CFR_ENABLED) += cfr.c
