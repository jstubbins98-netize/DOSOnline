# DOSonline! 1.0

User's Guide and Reference Manual | MS-DOS 6.22

DOSonline! turns your PC into a terminal for a bulletin board system
(BBS). You type at your keyboard. The board receives your keystrokes and
sends back its welcome screen, menus, messages and prompts. You can call
by telephone or reach an Internet board through a serial modem emulator.

**First time here?** Connect your equipment as described in Chapter 2,
then try the short test in Chapter 3. You do not need a BBS account or a
telephone call to do the test. If you use DOSBox, start with Chapter 9.

## Contents

    1   Equipment and installation
    2   Choosing and connecting a modem
    3   Your first five minutes
    4   F5: The Settings menu
    5   Configuring a Wi-Fi modem
    6   Calling a board by Internet or telephone
    7   Working online and ending a call
    8   How the terminal works
    9   Running under DOSBox
   10   Troubleshooting by symptom
   11   Quick reference

## 1. Equipment and installation

You will need an IBM-compatible PC with a 386 or later processor running
MS-DOS 6.22, a color text display (VGA recommended) and an available
standard PC serial port. A PC speaker is optional. Use code page 437 for
IBM line drawing. An original 8088 PC, an XT or a 286 cannot run this
version, even if it has MS-DOS 6.22.

The program runs in real mode. It needs neither Windows nor a DOS
extender. It interprets screen commands itself, so you need not install
ANSI.SYS or change CONFIG.SYS. Internet connections do not require a DOS
network driver when you use a modem or bridge as described below.

### From the distribution disk

Extract the program ZIP before copying it to a DOS disk. On a modern
computer, copy these two files to a DOS-readable disk or disk image:

    ONLINE.COM   The entire runnable program
    MANUAL.TXT   This guide, readable at the DOS prompt

To run directly from a floppy, type A: and press Enter, then type ONLINE
and press Enter. To install on a hard disk, insert the floppy in A: and
enter these commands, one line at a time:

    C:
    MD \ONLINE
    CD \ONLINE
    COPY A:\ONLINE.COM
    COPY A:\MANUAL.TXT
    ONLINE

If the directory already exists, skip MD. On subsequent visits, switch
to C:, type CD \ONLINE and then ONLINE. To read the manual a page at a
time before starting, use the DOS MORE utility:

    MORE < MANUAL.TXT

You may run the program without the manual file. It does not create a
settings file, a telephone directory or a transcript on disk.

## 2. Choosing and connecting a modem

The PC always talks to a serial device. What you put at the far end of
the cable determines what kind of call you can make.

    PC serial port       Device                 Destination
    --------------       ------                 -----------
    COM1 to COM4   -->   Telephone modem   -->  Telephone BBS
    COM1 to COM4   -->   Wi-Fi modem       -->  Internet BBS
    COM1 to COM4   -->   PC running tcpser -->  Internet BBS

### External telephone modem

Connect the PC to a Hayes-compatible external modem using a straight-
through RS-232 modem cable. Connect a compatible analog telephone line to
the modem's LINE jack. Turn on the modem. If it has a speaker, you may
hear a dial tone and the two modems negotiating during a call. Those
sounds come from the modem, not from the DOSonline! sound effects.

### Serial Wi-Fi modem

Use a modem designed for PC RS-232 levels and follow its wiring and power
instructions. Some retro adapters expose only 3.3 V or 5 V TTL pins. Do
not wire those pins directly to a PC serial port. Use a suitable RS-232
level converter. A matching connector alone does not assure compatibility.

The modem joins your wireless network. DOSonline! supplies the board's
name and port when you dial. See Chapter 5 for the setup command.

### Another computer running tcpser

A Raspberry Pi or modern computer can act as the modem. For two PC-style
RS-232 ports, use a null-modem connection, which crosses transmit and
receive. A USB-to-RS-232 adapter can supply the modern computer's port.
Do not add a second crossover if your cable already has one.

1. Connect the cable. Identify the adapter on the modern computer.
2. Set tcpser or its controller to that adapter and 2400 baud. Start the
   bridge. Leave it running throughout the call.
3. On the DOS PC select the corresponding COM port and 2400 baud in F5.
4. Test with F3. Once the test succeeds, dial with F1.

The two computers need not call their ports by the same name. The DOS
end might be COM2 while the Pi end is /dev/ttyUSB0. The speeds must match.
The port number in the F1 prompt belongs to the remote BBS. It is not
the COM number or the bridge's local listening port.

## 3. Your first five minutes

### Read the starting screen

A short chime announces startup. The top of the screen lists the startup
defaults and function keys. The first 24 rows form the terminal. The
25th row is the status line, reserved for DOSonline! It shows the active
settings, a prompt or the result of an operation.

For example, COM1 2400 8-N-1 means serial port 1, 2400 baud, eight data
bits, no parity and one stop bit. After a change, read the bottom row,
not the printed startup defaults. A port number here means DOSonline!
opened the port. It does not prove a modem is connected.

### Make a test without dialing

1. Leave the modem disconnected from any BBS and in command mode.
2. If it is not on COM1 at 2400 baud, first follow Chapter 4.
3. Press F3 once. The status line says "Waiting for modem...".
4. Within about three seconds, look for "Modem OK - F7 Help".

A typical exchange in the terminal looks like this:

    AT
    OK

DOSonline! sends the letters AT followed by a carriage return. Some
modems echo the command; others display only the answer. Either is fine.
The test accepts a complete line containing OK or the numeric result 0.
ERROR or 4 produces an error message. Silence produces a timeout.

A successful test checks the serial path in both directions. It does not
check the phone line, Wi-Fi connection or availability of a board. If the
test fails, turn to Chapter 10 before attempting a call.

### Command mode and online mode

In command mode, a modem interprets instructions such as AT. After it
reports CONNECT, it normally passes what you type to the remote system.
Do not press F3 or send setup commands while reading a board: the board
may receive those letters as your reply. DOSonline! does not decide for
you which mode your modem is in.

## 4. F5: The Settings menu

Press F5 to open Settings. A highlighted row marks your choice. Read the
bottom line for a hint about that particular row.

- Up and Down move the highlight. Moving up from the first row takes you
  to Cancel. Moving down from Cancel takes you back to the first row.
- Left and Right cycle through values. Enter on a setting advances it;
  it does not apply all the changes.
- Select Apply changes and press Enter to put the new values into use.
- Select Cancel and press Enter, or press Esc in the menu, to discard
  unapplied changes. This does not undo commands already sent to a modem.

The terminal continues receiving while the menu is on screen. When the
menu closes, the current terminal screen reappears. There is no scrollback:
text can move off the top while you are choosing settings.

### Serial port and speed

DOSonline! uses these standard port addresses. The addresses are shown
in hexadecimal for comparison with your adapter or BIOS documentation.

    Port    I/O base     Initial selection
    COM1     03F8h       Yes
    COM2     02F8h
    COM3     03E8h
    COM4     02E8h

Choose an unused port. A serial mouse driver or another communications
program can interfere. The program tries COM1 at startup. If that port
is in use, free it before launching DOSonline! A custom port address or
a USB-only device without a compatible UART is not directly supported.

Available speeds are 300, 1200, 2400, 4800, 9600 and 19200 baud. The
format is fixed at 8-N-1 with no flow control. Hang up before changing
port or speed. If a port change fails, the program tries to reopen the
previous port. Correct the selection and apply again.

**Example: COM2 at 9600.** Starting from the defaults, press F5, Right,
Down, Right, Right. Confirm that COM2 and 9600 appear. Move down to Apply
changes and press Enter. Check the bottom line, then press F3.

### Local echo (initially Off)

Echo means showing a copy of a key on your screen. Most modems and boards
send your characters back to you, so leave this off. If you type AT and
see AATT, two copies are being displayed. Turn local echo off. If you can
send commands and receive replies but never see your own typing, try On.

Turn echo off before entering a password. A blank password field is often
intentional. Local echo cannot prevent the remote system from echoing.

### Automatic line feed (initially Off)

A carriage return moves the cursor to the left margin. A line feed moves
it down one row. Most boards send both. If each line overwrites the last,
try On so an incoming carriage return also moves down. If lines become
double-spaced, select Off. This option does not change what Enter sends.

### Sound effects (initially On)

The PC speaker plays a startup chime, a short tick on entering Settings
or clearing the screen, and different notes for dialing and hanging up.
A ding accompanies a successful modem test, applying settings with sound
on, or a bell character from the board. An unsuccessful test or invalid
Internet dial entry sounds an alert. A dialing sound means the command
was sent, not that the call succeeded. Read the modem's reply.

Set Sound effects to Off and apply to mute the PC speaker cues for this
session. The next launch restores all startup defaults.

## 5. Configuring a Wi-Fi modem

Use this option only if the attached modem has an AT command for setup.
It sends one command. It does not scan for networks or store a wireless
password on your DOS disk.

1. Hang up. In F5 select the correct port and speed. Set Local echo to
   Off, choose Apply changes and test with F3.
2. Reopen F5. Highlight Wi-Fi modem setup and press Enter.
3. Read the proposed command, AT+CONFIG. Consult the modem's manual.
   If it uses a different command, press Ctrl-U and type that command.
4. Press Enter to transmit it. The terminal reappears. Complete the
   modem's own prompts as directed by its manufacturer.
5. Return the modem to command mode. If the modem changed its serial
   speed, match it in F5 before testing again.

The setup command must begin with AT, in either case, and contain at most
63 printable ASCII characters. The field is visible. Do not put a secret
in it. Esc at the field returns to Settings without sending. If asked to
apply changes first, do so and reopen F5. An ERROR after AT+CONFIG may
simply mean that your modem uses a different setup command.

## 6. Calling a board by Internet or telephone

### Editing a prompt

Type to add characters at the end. Backspace removes the last character.
Ctrl-U clears the whole field. Enter accepts it. Esc abandons the current
prompt. These editing keys apply to local prompts, not the remote BBS.
Long entries scroll to show their end. Accepted dial fields remain in
memory until you quit, even if you cancel at a later prompt. Check each
field before pressing Enter on a repeat call.

### F1: Internet BBS

First obtain the board's host name, TCP port and connection instructions.
Use a serial Internet modem, tcpser or the DOSBox modem. F1 cannot place
an Internet call through an ordinary telephone modem on its own.

1. At Host, type a DNS name or IPv4 address. Omit any scheme, slash,
   path or port. The limit is 127 characters. IPv6 is not supported.
2. At Port, press Enter to accept 23 or use Ctrl-U and enter the board's
   published port. Use one to five digits, in the range 1 to 65535.
3. At Dial prefix, accept ATDT unless your modem specifies another
   prefix. Enter up to 31 printable characters. Pressing Enter here
   completes the command and starts dialing if the fields are valid.

For example, suppose a listing reads bbs.example.org:2323. Split it up:

    Host:         bbs.example.org
    Port:         2323
    Dial prefix:  ATDT

DOSonline! sends the following line, followed by a carriage return:

    ATDTbbs.example.org:2323

This is an example address, not a live board. Substitute a real listing.
If the program reports an invalid entry, press a key to dismiss the
message, then F1 to correct the fields. No dial command was sent.

Your modem or bridge handles name lookup, TCP and any required Telnet
negotiation. If the board offers both raw TCP and Telnet, use the service
matching your bridge. DOSonline! does not implement SSH or TLS. Ordinary
Telnet is unencrypted. Do not reuse passwords from sensitive accounts.

### F2: Telephone

Use an actual telephone modem and a compatible line. Press F2, enter up
to 34 printable characters and check the number before pressing Enter.
The program adds ATDT, then the number and a carriage return. Do not type
ATDT in the number field. An empty field places no call. Use any required
outside-line access code or pause only as described by the modem manual.
Telephone charges may apply.

### Reading the answer

These are typical modem messages, not messages generated by DOSonline!
Exact wording depends on your equipment.

    CONNECT       The modem has opened a connection. Wait for the board.
    BUSY          The line is occupied. Try again later.
    NO DIALTONE   Check the telephone line and modem LINE jack.
    NO ANSWER     The remote modem did not answer.
    NO CARRIER    A connection failed or an existing call ended.
    ERROR         The modem rejected a command. Check the dial prefix.

A speed printed after CONNECT can differ from the bottom status line.
The status line describes the PC-to-modem link. Do not change it simply
because the modem reports a different connection speed.

## 7. Working online and ending a call

When CONNECT appears, give the board time to print its greeting. Some
boards wait for a single Enter before asking for a name. Follow the
board's instructions. A typical first visit may include these questions:

    Terminal type?       ANSI or ANSI-BBS
    Use color?           Yes
    Screen width?        80 columns
    Screen length?       24 lines
    Character set?       IBM PC or CP437

Choose plain ASCII if the board's color screens are difficult to read.
If offered a pause after each page, enable it. There is no scrollback or
session recording. The board's own Help command explains how to read mail,
post messages and leave the board. F7 displays local key help instead.

### Keyboard and display

Ordinary typing goes to the serial port immediately. Enter sends a
carriage return. Backspace sends ASCII 8; Delete sends 127. The arrow
keys send escape sequences. Esc at the terminal is sent to the host;
it cancels a prompt only when DOSonline! is asking a local question.

F6 clears the terminal and resets colors, cursor position, wrapping and
scrolling margins. It does not erase anything on the board, log you off,
or restore the startup page. If needed, use the board's redisplay command
afterward. F7 shows two help lines in succession. Press a key to advance
and another to return. Those two keystrokes are not sent to the host.

### Finish the call before quitting

1. Use the board's logoff or goodbye command. Wait for its reply.
2. If still connected, press F4 once and let the modem finish. The
   program waits about a second and a half, sends +++, waits again and
   sends ATH0 followed by a carriage return. The pauses let a compatible
   modem distinguish the escape sequence from ordinary typing.
3. Look for OK, NO CARRIER or the modem's disconnected indication. The
   hang-up sound is not confirmation. If you are using tcpser, stop the
   bridge only after the call has ended.
4. Press F8, then Y to return to DOS. Any other key cancels the exit.

F8 does not issue a hang-up command. Never rely on quitting to end a
chargeable call. On normal exit the program restores the saved serial
registers and clears the screen in 80-column color text mode.

## 8. How the terminal works

DOSonline! repeatedly checks the serial chip (UART), services the speaker
and checks the keyboard. It reads incoming bytes in small batches. A
printable byte becomes a character on an internal 80-by-24 screen. Each
cell also holds a display attribute, such as bright yellow on blue. The
program copies changed cells to PC color text memory. The bottom status
line is outside that screen, so the board cannot scroll it away.

Not every byte prints. A bell requests a ding. A tab advances to a fixed
stop every eight columns. A sequence beginning with Escape can move the
cursor or change the color of later characters. For example, a board can
send Escape followed by [31m to select red, print a warning and send
Escape followed by [0m to return to the normal display.

The terminal understands common ANSI-BBS and VT100 operations:

- Cursor positioning, save and restore, visibility and automatic wrap.
- Erasing part or all of a line or screen; inserting and deleting text.
- Scrolling regions, reverse index and line insertion or deletion.
- Eight base foreground and background colors, bright foreground colors
  and inverse video. CP437 bytes display directly through the PC font.
- Normal and application cursor keys. For example, Up sends Escape [ A
  in normal mode and Escape O A in application mode, without spaces.
- Automatic answers to supported device status, cursor position and
  terminal identification requests. No manual reply is necessary.

This is a subset, not complete VT100 emulation. There is no UTF-8 decoder,
bitmap graphics mode, XMODEM, YMODEM or ZMODEM transfer function. Do not
start a binary download expecting a file to appear on disk. The program
will interpret the incoming bytes as terminal data.

At 8-N-1 each character takes ten serial bits: one start bit, eight data
bits and one stop bit. At 2400 baud the upper limit is about 240 characters
per second. Large color screens can take time. If a slower computer loses
characters at high speeds, reduce the rate at both ends. The program polls
the UART rather than using an interrupt-driven queue or flow control.

## 9. Running under DOSBox

DOSBox can simulate a telephone-style modem that actually connects to an
Internet board. You do not need a physical serial cable for this setup.
These examples use classic DOSBox 0.74. Other editions may differ.

1. Extract ONLINE.COM and MANUAL.TXT into a dedicated folder on the host.
   For this example, assume the host folder is C:\DOSAPPS\ONLINE.
2. With DOSBox closed, find the existing [serial] section in its active
   configuration file. Set the serial1 entry as follows:

       [serial]
       serial1=modem listenport:0

3. Start DOSBox. At its prompt, mount just the program folder. Substitute
   your actual host path. On Linux or macOS use a path such as
   /home/user/online or /Users/user/online instead of the Windows path.

       MOUNT C "C:\DOSAPPS\ONLINE"
       C:
       ONLINE

4. Press F3. Expect OK from the simulated modem. Press F1 and enter a
   board's published host and port. Accept ATDT as the dial prefix.
5. Log off, disconnect and quit as in Chapter 7. At the DOSBox prompt,
   type EXIT to close DOSBox.

The virtual modem uses the host computer's network connection. It does
not need Wi-Fi setup through F5. An OK from the virtual modem verifies
only the local test. DOSBox emulates DOS; it is not an installation of
Microsoft MS-DOS 6.22.

## 10. Troubleshooting by symptom

**DOS says Bad command or file name.** Type DIR ONLINE.COM. If the file
is missing, check the drive, directory and whether the ZIP was extracted.
Run ONLINE, not the product name. In DOSBox check the mounted folder.

**Port unavailable or Port error.** Check the adapter address in Chapter
4. Select an installed port and apply. Free any serial mouse or modem
driver using it. In DOSBox check that serial1 is configured as a modem
and restart DOSBox after editing its configuration.

**No OK - check modem and speed.** Make sure the modem is powered, in
command mode and set to return result codes. Confirm 8-N-1, the speed and
the cable type. A running bridge must own the correct modern adapter. If
the modem returns only an echoed AT, that is not the required OK reply.

**F3 works but F1 fails.** The cable is probably working. Check the
network connection at the modem or bridge, the board's published port,
the spelling of the host and the required dial prefix. A telephone-only
modem cannot resolve Internet names. Try another known working board to
distinguish a local problem from an unavailable service.

**Garbled text or missing letters.** Match speed and framing first. If
letters are readable but box corners look wrong, select IBM PC graphics
on the board and CP437 on the PC. If text is lost mainly during rapid
scrolling, try a lower baud rate on both ends.

**Typing appears twice or not at all.** Review Local echo in Chapter 4.
If the problem is limited to a password prompt, leave echo off. For
extra blank lines or overwritten lines, review Automatic line feed.

**The bottom of a menu is missing.** Ask the BBS for 24 lines, not 25.
If the display stays in an odd color or the cursor disappears after a
broken connection, press F6. This clears all visible terminal text.

**F4 does not disconnect.** Wait for the full escape sequence to finish.
Check the modem's escape character, guard time and hang-up command. If
necessary use the modem's physical disconnect control. Verify that the
call has ended before leaving the computer.

## 11. Quick reference

    Key       In the terminal
    F1        Internet BBS: host, TCP port, dial prefix
    F2        Telephone: number only; ATDT is added automatically
    F3        Test modem with AT while in command mode
    F4        Attempt hang-up with +++ and ATH0
    F5        Settings and Wi-Fi modem setup
    F6        Clear and reset terminal display
    F7        Two-part key guide; press a key after each part
    F8        Quit to DOS; Y confirms, any other key returns

    Key       In a local entry field
    Enter     Accept this field
    Esc       Abandon this prompt
    Ctrl-U    Clear the field
    Backspace Remove the last character

    Key       In Settings
    Up/Down   Move between rows
    Left/Right or Enter  Cycle a setting
    Enter     Run the selected action, including Apply changes
    Esc       Discard pending changes and return to the terminal

    Defaults  COM1, 2400 baud, 8-N-1, no flow control
              Echo off, automatic line feed off, sound on
              Internet port 23, prefix ATDT
