# DOSonline!

A standalone MS-DOS 6.22 port of CommodoreOnline! for 386 and newer PCs.
Run `ONLINE.COM` in DOS. See [the user manual](Manual.md) for wiring, keys,
modem setup and DOSBox configuration.

The Commodore terminal parser, AT command builders, modem reply detection,
function keys and settings flow are adapted from `commodoreOnline!`. The
PC front end uses BIOS keyboard services, direct color text memory, polled
8250-compatible UARTs and PIT channel 2 for nonblocking speaker cues.
The freestanding GCC `-m16` build uses 386 instructions in real mode. DOS
loads the flat COM image at offset 100h, with code, data and stack in one
segment. The linker reserves at least 16 KiB for the stack.

## Build on x86 Linux

Use GNU Make, GCC with `-m16` support and binutils with `elf_i386` support.
No DOS SDK or 32-bit C library is needed.

- `make` builds `build/ONLINE.COM`.
- `make check` also runs native terminal, Internet dial and Wi-Fi tests.
- `python3 tests/smoke.py` runs the COM program inside DOSBox 0.74 on a
  dedicated X11 display with xdotool. It uses a loopback-only test server,
  exercises the settings and modem keys, dials, checks an ANSI response,
  transmits typed bytes and quits. Set `SNAPSHOTS=1` to capture screens
  with xwd. DOSBox reports DOS 6.22 for this test; it is not a real DOS boot.
- `make dist` builds a DOS-ready ZIP with CRLF documentation and a separate
  source ZIP for modern development systems.
