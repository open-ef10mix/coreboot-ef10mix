/* SPDX-License-Identifier: GPL-2.0-only */

/* Required by soc/intel/baytrail ACPI even when LPE audio is disabled. */
Scope (\_SB.PCI0.LPEA)
{
	Name (GBUF, ResourceTemplate () {})
}

Scope (\_SB)
{
	Method (_INI, 0)
	{
		If (CondRefOf (\_OSI))
		{
			If (_OSI ("Windows 2012"))
			{
				OSYS = 2012
			}
			If (_OSI ("Windows 2013"))
			{
				OSYS = 2013
			}
			If (_OSI ("Windows 2015"))
			{
				OSYS = 2015
			}
		}
	}

	Device (MBID)
	{
		Name (_HID, "INT33BD")
		Name (_CID, "INT33BD")
		Name (_HRV, 0x02)
		Name (_UID, 1)

		Method (_CRS, 0, Serialized)
		{
			Name (RBUF, ResourceTemplate ()
			{
				Memory32Fixed (ReadWrite, 0xE00000D0, 0x0000000C)
			})
			Return (RBUF)
		}

		OperationRegion (REGS, 0x87, 0x00, 0x30)
		Field (REGS, DWordAcc, NoLock, Preserve)
		{
			PORT, 32,
			REG,  32,
			DATA, 32,
			MASK, 32,
			BE,   32,
			OP,   32,
		}

		Name (AVBL, 0)
		Method (_REG, 2, NotSerialized)
		{
			If (Arg0 == 0x87)
			{
				AVBL = Arg1
			}
		}

		Method (READ, 3, Serialized)
		{
			Local0 = 0xFFFFFFFF
			If (AVBL == 1)
			{
				OP = 0
				PORT = Arg0
				REG = Arg1
				BE = Arg2
				Local0 = DATA
			}
			Return (Local0)
		}

		Method (WRIT, 4, Serialized)
		{
			If (AVBL == 1)
			{
				OP = 1
				PORT = Arg0
				REG = Arg1
				BE = Arg2
				DATA = Arg3
			}
		}

		Method (MODI, 5, Serialized)
		{
			If (AVBL == 1)
			{
				OP = 2
				PORT = Arg0
				REG = Arg1
				BE = Arg2
				DATA = Arg3
				MASK = Arg4
			}
		}
	}
}
