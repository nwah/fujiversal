# msx/unapi

A 16K MSX cartridge ROM that implements the FUJINET MSX-UNAPI spec over the
adapter's IO window, so programs anywhere in the machine can reach the FujiNet,
and carries FujiNet BASIC: the `CALL` commands, the `N:` device and `LPT:`
printing to the FujiNet printer.

## Layout

| File | Defines |
|------|---------|
| `src/header/msx_rom_header.asm` | ROM header: `AB`, INIT, STATEMENT, DEVICE, the `FUJINET` tag at 4010h and a direct entry at 4018h |
| `src/init.s` | INIT: sets up the EXTBIO hook block and installs the hook unless it is already installed |
| `src/do_extbio.s` | EXTBIO handler: answers UNAPI discovery and dispatches calls |
| `src/unapi_entry.s` | UNAPI routine dispatcher |
| `src/fuji_call.c`, `fuji_call.h`, `fuji_call.inc` | Builds FujiBus packets and exchanges them with the FujiNet |
| `src/checksum.s` | `fuji_calc_checksum`: the FujiBus checksum over one buffer, seeded to continue across two |
| `src/port_*.s`, `portio.h`, `portio.inc` | Byte and SLIP-framed IO through the window |
| `src/timeout.s` | Loop-counted timeouts for the port routines |
| `src/getslt.s`, `getwrk.s`, `toupper.s` | Slot, work-area and string helpers |
| `src/const.s`, `const.inc` | UNAPI identifier, implementation name, routine table, and BIOS and work-area addresses |
| `src/basic/basic.c`, `basic.h` | FujiNet BASIC: one handler per `CALL` command, the `N:` device and printer output |
| `src/basic/dispatch.asm` | INIT, the STATEMENT and DEVICE dispatchers, BASIC's argument parsers for C, and the boot and printer hooks |
| `src/main.c` | Empty `main()` that the C runtime requires |
| `pragma.inc` | z88dk pragmas: code at 4000h, no heap or stdio |

## How it fits

The msx_proto_260402 firmware serves it from subslot 1 of the cartridge, with
the IO window at BFFCh in page 2 of the same subslot and a copy at 7FFCh, over
the ROM's last four bytes, which the ROM uses: a call changes no slots, so its
buffers can be anywhere but page 1, and those four bytes must stay padding
(the top-level build checks). CONFIG or the user ROM sits in subslot 0, and
Nextor (msx/nextor3), when enabled, in subslot 2. With mode $1C the slot is
left unexpanded and holds only this ROM and the window.
Programs reach the FujiNet through it by EXTBIO; a client that initialises
first finds it by the 4010h tag and calls it at 4018h. Routine numbers match
fujinet-lib.

## FujiNet BASIC

`src/basic` is [msx-fujinet-basic](https://github.com/nwah/msx-fujinet-basic)
at d313f58, version 0.3.2; its README lists the commands. Here it builds
against fujinet-lib, whose MSX `fuji_bus_call()` calls `fuji_unapi_call()`.
This ROM defines that itself, so a BASIC command goes straight to the packet
code: no EXTBIO, no inter-slot call, and no slot changes, since the window's
page 1 copy is in reach.

INIT is also what a client that started first calls to hook EXTBIO, CONFIG
among them, so it only hooks EXTBIO and plants a hook at H.READ, both in
system RAM. BASIC's BSS, at CC00h to below D800h, is set up at BASIC's first
prompt, when H.READ first fires, or by the first `CALL` or `N:` request if an
AUTOEXEC.BAS runs before that. At that prompt the banner prints, the printer
hooks go in and HIMEM is lowered to the BSS. A machine that boots MSX-DOS from
Nextor never reaches it, so DOS programs keep all of page 3. The hooks reach
this ROM by `CALLF` with the slot ID `GETSLT` gives, subslot included.

## Build

`make unapi-rom` at the top level builds `build/unapi/r2r/msxrom/unapi.rom`.
It needs z88dk. MekkoGX and the fujinet-lib release are fetched and pinned by
`Makefile`. The top-level build also checks that BSS ends at or below D800h.
