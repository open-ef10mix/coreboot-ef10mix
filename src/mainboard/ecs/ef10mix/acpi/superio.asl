/* SPDX-License-Identifier: GPL-2.0-only */

Device (PS2K)
{
	Name (_HID, EisaId ("PNP0303"))
	Name (_CID, EisaId ("PNP030B"))

	Name (_CRS, ResourceTemplate ()
	{
		IO (Decode16, 0x60, 0x60, 0x01, 0x01)
		IO (Decode16, 0x64, 0x64, 0x01, 0x01)
		IRQNoFlags () { 1 }
	})
}

Device (PS2M)
{
	Name (_HID, EisaId ("PNP0F13"))

	Name (_CRS, ResourceTemplate ()
	{
		IRQNoFlags () { 12 }
	})
}
