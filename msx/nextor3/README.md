# msx/nextor3

A Nextor 3.0 kernel ROM whose driver makes the FujiNet disk slots Nextor
devices: device 1 is slot 1, up to slot 4.

## Layout

| File | Defines |
|------|---------|
| `src/driver.asm` | The driver bank: driver and device queries, sector reads and writes |
| `src/nextor3.inc` | Kernel, BIOS and result-code constants |
| `Makefile` | Downloads the kernel base file and puts the ROM together |

## Build

`make nextor-rom` at the top level builds `build/nextor3/nextor3.rom`, a
128K ASCII16 image. It needs z88dk. The first build downloads Konamiman's
kernel base file into `build/nextor3/base/`. The ROM is put together as
section 3.1 of the Nextor 3.0 Driver Development Guide describes, so no
`mknexrom` is needed.

## How it fits

The msx_proto_260402 firmware serves it from subslot 2 of the cartridge
when a ROM mode command sets bit 1 ($3E alone, $3F beside the user ROM).
The image is part of the firmware's data, held in RAM beside the user ROM
pool, so it never shares the pool with a user ROM. Each mode command that
enables it puts its banks back to their power-on state. With Nextor and no
user ROM, subslot 0 is left empty so CONFIG does not run again.

A mode that enables Nextor and clears bit 3 also makes subslot 3 a 128K
memory mapper (ports FCh-FFh, write-only), taken from the upper half of the
user ROM pool. A user ROM beside it must fit in 128K, and mode bit 6 (user
ROM B) keeps it off. On a 64K MSX2 this is what lets Nextor boot in MSX-DOS
2 mode: that mode needs a 128K mapper, and less boots MSX-DOS 1 mode.

The RAM is opt-in. Bit 3 is set in the power-on mode (3Ch) every CONFIG
sends, so the RAM stays off unless CONFIG clears it, which it does when the
FujiNet's `enable_msx_ram` setting is on. Some MSX-DOS 1 disks (Columns, for
one) hang during Nextor's boot with the RAM on, before their boot sector
runs; with it off they boot in MSX-DOS 1 mode on the internal RAM.

The driver has no transport of its own. It finds the UNAPI ROM in subslot 1
by the `FUJINET` tag at 4010h and calls the fixed entry at 4018h through
`CALSLT`. Interrupts stay off for each call, since `CALSLT` has the kernel
out of page 1. The parameter block and a 512 byte bounce buffer, for
transfers that reach into page 2, are in the page 3 work area the kernel
allocates.

## Devices

- Availability comes from the device slot table: a slot with nothing in it,
  or holding a ROM, is offline.
- Only slots holding a disk get a drive at boot, in slot order, so there
  are as many drives as mounted disks. Empty slots and ROMs are kept out of
  the partition search. Each drive takes about 1.5K of page 3 in MSX-DOS 1
  mode, and some DOS 1 games (Columns) put their stack where that pushes
  the kernel's code, so empty slots taking drives would crash them.
- A media change is a change in a slot's table entry. Remounting the same
  image is not seen as one.
- One fetch of the table answers for all four devices for about 2 seconds
  (120 frames), so a change of image can take that long to be seen. A
  failed read or write fetches it again on the next query.
- An image whose PERCOM geometry fits a floppy (up to 84 tracks, 2 sides
  and 36 sectors per track of 512 bytes) is a floppy: it reports that
  geometry and its size, and Nextor maps a drive to sector 0 with no
  partition search. Anything else is a hard disk and reports no size, since
  the PERCOM block gives none past 255 tracks.
- FORMAT works on a 360K or 720K floppy image. It writes an MSX-DOS 1 boot
  sector, empty FATs and an empty root directory, and leaves the data area
  alone; in DOS 2 mode the kernel then writes its own boot sector. Other
  floppy sizes can't be formatted.
- A failed read is `.NRDY`, a failed write `.WPROT`: a NAK doesn't say which.
