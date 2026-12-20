# DOSonline! 1.0

Serial terminal for MS-DOS 6.22

## Getting started

Use a 386 or later PC with a color text display (VGA recommended), a
standard PC serial port, and a Hayes-compatible modem or serial modem
emulator. The program uses real mode. No Windows, DOS extender, ANSI.SYS
or network driver is required. It uses the PC's built-in text font; use
code page 437 for IBM box drawing.

Copy ONLINE.COM onto a disk or into a directory on your DOS machine.
For example, with the program on drive A:

    C:
    MD \ONLINE
    COPY A:\ONLINE.COM C:\ONLINE
    CD \ONLINE
    ONLINE

The first 24 rows are the terminal. The last row shows live settings,
prompts and modem test results. Use F7 for brief help. Press F8 then Y
to leave. On exit, the program restores the serial registers and clears
the screen in 80-column color text mode.

## Connecting a modem

Use a straight-through RS-232 modem cable for an external PC modem.
For a second computer running tcpser, use a null-modem connection between
the two RS-232 ports. A USB-to-RS-232 adapter can provide the second port.
Do not connect TTL serial pins directly to RS-232. Use an appropriate
level converter. Close any mouse or communication driver using that port.

Press F5. Up and Down select a row. Left, Right or Enter changes a value.
Choose Apply changes and press Enter. Esc discards pending changes.
Settings last until you exit. Hang up before changing ports or speeds.

- Serial port: COM1 (3F8h), COM2 (2F8h), COM3 (3E8h) or COM4 (2E8h).
- Baud rate: 300, 1200, 2400, 4800, 9600 or 19200. Start at 2400.
  Set both ends to 8 data bits, no parity, 1 stop bit, no flow control.
- Local echo: normally off. Turn it on if your typing is invisible.
  Turn it off if you see two of each character or before typing secrets.
- Automatic line feed: on for hosts sending just a carriage return.
  If every other line is blank, turn this option off.
- Sound effects: enable or mute the PC speaker, including the bell.

Press F3 in modem command mode. The program sends AT and waits about
three seconds for OK or 0. If you see ERROR, check the modem command
set. No reply? Check port, speed, cable, power and modem echo/result
settings. If characters are lost on a slow PC, reduce the speed on both
ends. This is a polling terminal without hardware flow control.

## Calling a bulletin board

F1 Internet BBS: use a serial Wi-Fi modem or a bridge such as tcpser.
The modem, not DOS, handles networking. You don't need a DOS TCP stack.

1. Enter a host name or IPv4 address, without http:// or a port.
2. Enter the board's published TCP port. The initial value is 23.
3. Confirm the dial prefix, normally ATDT. Press Enter to dial.

For example, the command for a board at bbs.example.org on port 2323
would be ATDTbbs.example.org:2323 followed by Return. This is an example
address only. Use a real board's published settings. If your board needs
Telnet negotiation, configure it on the modem or bridge. Plain Telnet
is not encrypted. Do not reuse sensitive passwords.

F2 Telephone: enter the telephone number and press Enter. This sends ATDT
followed by your number. Use a telephone modem and a compatible line.
Normal call charges may apply.

At either prompt, Backspace deletes the last character, Ctrl-U clears
the field and Esc leaves the prompt. Fields retain entries this session.
After CONNECT, follow the board's directions. Enter sends a carriage
return. Arrow keys send ANSI or application cursor sequences. The screen
supports common VT100 movements, scrolling, erasing, ANSI foreground and
background colors, bright text, inverse video and native CP437 graphics.
Choose 80 columns and 24 lines when the board asks. This is a terminal,
not a full VT emulation or file-transfer program.

F4 Hang up: log off the board first. F4 pauses, sends +++, pauses again
and sends ATH0. Wait for the modem's reply. F8 exits but does not send a
hang-up command. F6 resets the display without disconnecting the modem.

## Wi-Fi setup and sounds

While disconnected and in command mode, switch local echo off and apply
any pending changes. Reopen F5 and select Wi-Fi modem setup. The suggested
command is AT+CONFIG. Replace it if your modem uses another command. Enter
sends one AT command. Follow the modem's instructions in the terminal.
The setup field is visible; do not type a password into that field.

The PC speaker plays a startup chime, dialing and hang-up notes, a short
menu tick, and a ding on a successful modem test, settings confirmation
or incoming BEL. An alert sounds on modem test failure. Use F5 to mute.

## Trying the program in DOSBox

Set the following in your DOSBox configuration before starting DOSBox:

    [serial]
    serial1=modem listenport:0

Mount the folder holding ONLINE.COM as a DOS drive, switch to that drive
and type ONLINE. Select COM1 and press F3. DOSBox's simulated modem should
reply OK. Use F1 to dial an accessible board. DOSBox emulates DOS; it is
not an installation of Microsoft's MS-DOS 6.22.
