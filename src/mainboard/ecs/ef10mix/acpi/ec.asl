/* SPDX-License-Identifier: GPL-2.0-only */

Scope (\_SB)
{
	Device (SLPB)
	{
		Name (_HID, EisaId ("PNP0C0E"))
	}

	Device (LID0)
	{
		Name (_HID, EisaId ("PNP0C0D"))
		Method (_LID, 0, NotSerialized)
		{
			If (\_SB.PCI0.LPCB.EC0.ECOK)
			{
				Return (\_SB.PCI0.LPCB.EC0.LSTE)
			}
			Return (1)
		}
	}

	Device (ECSM)
	{
		Name (_HID, "PURI4543")
		Name (_UID, 0)
		Name (_CRS, ResourceTemplate ()
		{
			IO (Decode16, 0x0E00, 0x0E00, 0x01, 0x80)
			IO (Decode16, 0x0E80, 0x0E80, 0x01, 0x80)
			IO (Decode16, 0x0F00, 0x0F00, 0x01, 0x80)
			IO (Decode16, 0x0F80, 0x0F80, 0x01, 0x80)
		})
	}
}

Scope (\_SB.PCI0.LPCB)
{
	Device (FNBT)
	{
		Name (_HID, "FNBT0000")
		Name (_UID, 0)
		Method (FNST, 1, NotSerialized)
		{
			Local0 = \_SB.PCI0.LPCB.EC0.PKDE
			Sleep (10)
			Return (Local0 & 1)
		}
	}

	Device (EC0)
	{
		Name (_HID, EisaId ("PNP0C09"))
		Name (_UID, 1)
		Name (_GPE, 0x18)
		Name (ECOK, 0)

		Method (_STA, 0, NotSerialized)
		{
			Return (0x0F)
		}

		Name (_CRS, ResourceTemplate ()
		{
			IO (Decode16, 0x62, 0x62, 0x01, 0x01)
			IO (Decode16, 0x66, 0x66, 0x01, 0x01)
		})

		OperationRegion (ECXP, EmbeddedControl, 0x00, 0xFF)
		Field (ECXP, ByteAcc, Lock, Preserve)
		{
			Offset (0x00),
			XIF0, 16,
			XIF1, 16,
			XIF2, 16,
			XIF3, 16,
			XIF4, 16,
			XIF5, 16,
			Offset (0x32),
			XST0, 16,
			XST1, 16,
			XST2, 16,
			XST3, 16,
			XTP0, 16,
			XCIN, 1,
			, 1,
			XTIN, 1,
			Offset (0x40),
			XSEC, 8,
			Offset (0x71),
			LSTE, 1,
			Offset (0x9B),
			PKDE, 1,
		}

		Method (_REG, 2, NotSerialized)
		{
			If (Arg0 == 3)
			{
				ECOK = Arg1
				If (Arg1 == 1)
				{
					XSEC = 0x05
				}
			}
		}

		/* Battery change */
		Method (_Q06, 0, NotSerialized)
		{
			Sleep (10)
			Notify (BAT1, 0x81)
			Notify (BAT1, 0x80)
		}

		/* AC change */
		Method (_Q07, 0, NotSerialized)
		{
			Sleep (10)
			Notify (AC0, 0x80)
			Notify (BAT1, 0x80)
		}

		/* Fn+F1 airplane mode */
		Method (_Q0A, 0, NotSerialized)
		{
			Notify (FNBT, 0x8B)
		}

		Method (_Q2B, 0, NotSerialized)
		{
			Notify (FNBT, 0x9B)
		}

		/* Fn+F2 sleep */
		Method (_Q0B, 0, NotSerialized)
		{
			Notify (\_SB.SLPB, 0x80)
		}

		/* Fn+F6 display toggle */
		Method (_Q0F, 0, NotSerialized)
		{
			Notify (FNBT, 0x82)
		}

		Method (_Q2C, 0, NotSerialized)
		{
			Notify (FNBT, 0x92)
		}

		/* Fn+F7 brightness down */
		Method (_Q10, 0, NotSerialized)
		{
			\_SB.PCI0.GFX0.DECB ()
		}

		/* Fn+F8 brightness up */
		Method (_Q11, 0, NotSerialized)
		{
			\_SB.PCI0.GFX0.INCB ()
		}

		/* Lid open / close */
		Method (_Q16, 0, NotSerialized)
		{
			Notify (\_SB.LID0, 0x80)
		}

		Method (_Q19, 0, NotSerialized)
		{
			Notify (\_SB.LID0, 0x80)
		}

		Device (AC0)
		{
			Name (_HID, "ACPI0003")
			Name (_PCL, Package () { \_SB.PCI0 })
			Method (_PSR, 0, NotSerialized)
			{
				If (ECOK)
				{
					Return (XCIN)
				}
				Return (1)
			}
		}

		Device (BAT1)
		{
			Name (_HID, EisaId ("PNP0C0A"))
			Name (_UID, 1)
			Name (_PCL, Package () { \_SB.PCI0 })
			Name (PBIF, Package ()
			{
				1, 3300, 3300, 1, 11100, 330, 165, 10, 10,
				"CMPC", "00001", "Li-ion", "ECS"
			})
			Name (PBST, Package () { 0, 0, 0, 0 })

			Method (_STA, 0, NotSerialized)
			{
				If (ECOK && XTIN)
				{
					Return (0x1F)
				}
				Return (0x0F)
			}

			Method (_BIF, 0, NotSerialized)
			{
				If (ECOK && XTIN)
				{
					PBIF[0] = XIF0
					PBIF[1] = XIF1
					PBIF[2] = XIF2
					PBIF[3] = XIF3
					PBIF[4] = XIF4
					PBIF[5] = XIF5
				}
				Return (PBIF)
			}

			Method (_BST, 0, NotSerialized)
			{
				If (ECOK && XTIN)
				{
					PBST[0] = XST0
					PBST[1] = XST1
					PBST[2] = XST2
					PBST[3] = XST3
				}
				Return (PBST)
			}
		}
	}
}
