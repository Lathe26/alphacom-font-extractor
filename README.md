# Alphacom Font Extractor

Given a binary firmware file extracted from an Alphacom printer, such as the Sprinter 40, extract its font as ASCII art.

`alphacom-font-extractor` is the command-line program that performs this work.

This program can be built for Windows and Linux.  MacOS is theoretically supported but not confirmed.


# Usage

Example of how to use `alphacom-font-extractor` on Linux (the $ is prompt character and not typed by the user):
```
$ alphacom-font-extractor --input-file firmware-dump.bin --scan-for-font

Potential start of font data found at locations:
   offset 541 (0x21D), address 2589 (0xA1D)

$ alphacom-font-extractor --input-file firmware-dump.bin --start-offset 541

        !     "     #     $     %     &     '     (     )     *     +     ,     -     .     /
 $20   $21   $22   $23   $24   $25   $26   $27   $28   $29   $2A   $2B   $2C   $2D   $2E   $2F
..... ..#.. .#.#. .#.#. ..#.. ##... .#... .##.. ...#. .#... ..#.. ..... ..... ..... ..... .....
..... ..#.. .#.#. .#.#. .#### ##..# #.#.. .##.. ..#.. ..#.. #.#.# ..#.. ..... ..... ..... ....#
..... ..#.. .#.#. ##### #.#.. ...#. #.#.. .#... .#... ...#. .###. ..#.. ..... ..... ..... ...#.
..... ..#.. ..... .#.#. .###. ..#.. .#... #.... .#... ...#. ##### ##### ..... ##### ..... ..#..
..... ..#.. ..... ##### ..#.# .#... #.#.# ..... .#... ...#. .###. ..#.. .##.. ..... ..... .#...
..... ..... ..... .#.#. ####. #..## #..#. ..... ..#.. ..#.. #.#.# ..#.. .##.. ..... .##.. #....
..... ..#.. ..... .#.#. ..#.. ...## .##.# ..... ...#. .#... ..#.. ..... .#... ..... .##.. .....
..... ..... ..... ..... ..... ..... ..... ..... ..... ..... ..... ..... #.... ..... ..... .....

<output continues...>
```

In the above, the first command-line asks `alphacom-font-extractor` to scan the firmware file `firmware-dump.bin` for potential places the font starts at.  This step uses a heuristic so some firmware files may report multiple potential font starting points, which means the user will need to try each starting point in the second command-line to find the correct one.  The potential font starting points are reported both as offsets from the start of the file and as memory addresses assuming the printer utilized a 6500/1 microcontroller.  This first command-line is not necessary if the user already knows either the offset or address of the font's starting point.

The second command-line displays the font using ASCII art.  This requires either passing in the offset value using `--start-offset` (shown here) or the address value using `--start-address` options.

The list of command-line options is:
```
 -i, --input-file <filename>
    Input firmware filename (required).  Use '-' as the filename to read
    the firmware data from standard input instead.
 -o, --output-file <filename>
    Output filename (optional).  Default is to print to standard output.
 -f, --start-offset <offset>
    Starting offset in bytes from the start of the input file for the font
    data.  Offset format can be in decimal, hexadecimal (0x prefix), binary
    (0b prefix), or octal (0 prefix).  Typically, --start-offset or
    --start-address is required.
 -d, --start-address <address>
    Starting address of the font data.  This value should be greater than
    or equal to 0x800.  Address can be specified in hexadecimal, decimal,
    octal, or binary; similar to --start-offset.  Typically, --start-offset
    or --start-address is required.
 -l, --letters-per-line <num>
    Number of letters to display per line (default: 16)
 -m, --first-letter <char>
    First letter to extract (default: ' ')
 -n, --last-letter <char>
    Last letter to extract (default: '~')
 -s, --scan-for-font
    Scan for potential starting points for font data and report matching
    offsets and addresses.  Use this to find values for later invocations
    that use --start-offset or --start-address.
 -u, --unicode
    Display the font using Unicode characters instead of ASCII.
```


# Supported Printer Models

Alphacom was a company that made a family of printers.  They also allowed other companies to re-badge Alphacom printers as their own.  The re-badge involved only changing the nameplate on the top and/or the sticker on the bottom of the printer.

![Tele-Total SPRINTER 20 and OMNIPrint printers](docs/Tele-Total_and_OMNIPrint_printers.jpg)

Below is a list of printers supported by `alphacom-font-extractor` as well as their re-badged names.  This list is incomplete.

1. Alphacom's SPRINTER 40
    1. Mattel Electronics's SPRINTER 40
    2. Mattel Electronics's BFQ9SQSPRINTER 40
    3. OMNIPrint's OMNIPrint
    4. storz's OMNIPrint
2. Alphacom's Alphacom 20
    1. Tele-Total's SPRINTER 20

Below is a list of printers that may be supported:

1. Printers that exist but are not confirmed as supported:
    1. Alphacom's Alphacom 42 (early model with edge-connector on back)
2. Printers unconfirmed to exist; based off advertised Olivetti thermal printer mechanisms (Alphacom used some Olivetti mechanisms in their known printers):
    1. Alphacom's Alphacom 16
    2. Alphacom's Alphacom 28

Below is a list of Alphacom printers known to **not** be supported:

1. Alphacom VP42 (font uses a different format to support Commodore-specific characters)


# Firmware and Font Details

The firmware file is a raw binary dump from the microcontroller from a supported Alphacom printer.  Thus far, the 6500/1 microcontroller is the only microcontroller using Alphacom firmware currently known to use the supported font format.  The 6500/1 was manufactured by MOS Technology (original creator), Rockwell International, and other companies.  The firmware from the 6500/1 microcontroller is 2 KB in size.

In various Alphacom printer models, the microcontroller has different labels on the chip package, often indicating different firmware.

![Rockwell 6500/1 from Mattel Electronics SPRINTER40](docs/SPRINTER40-11_chip.jpg)

![Rockwell 6500/1 from OMNIPrint printer](docs/SPRINTER40-13_chip.jpg)

![Rockwell 6500/1 from from Tele-Total SPRINTER 20 printer](docs/SY2012-11_chip.jpg)

Theoretically, `alphacom-font-extractor` can support firmware from any microcontroller and firmware that is any size.  However, the digital format for the font stored in firmware needs to match the one used by Alphacom in the 6500/1.  Alphacom is known to have used other microcontrollers in other models of their printers but the font format for those printers is unknown.

The font format uses 1 bit per pixel, using the typical representation that if the bit is ON then a dot is printed on the paper.  A column of 8 pixels for a single character is stored using a single byte.  Bit 0 of the byte represents the pixel in the top row and bit 7 is the bottom row.  The font is organized in memory where the bytes for all left-most columns (1st column) for all the ASCII characters from the space character to the tilde character are stored as the first 95 bytes of the font.  This is followed by the bytes for the 2nd column of all the characters in the font, then the 3rd column bytes, then the 4th column bytes, and finally the 5th column bytes as the right-most columns.

Extracting the font from a 6500/1 microcontroller is out of scope of `alphacom-font-extractor`.  Users wishing to extract firmware from a 6500/1 can review the following references:
- [MOS 6500/1 Microcontroller ROM Reader](https://github.com/go4retro/6500Dump)
- [6500/1 microcontroller ROM dump board](https://github.com/schlae/6500-1-brain-dumper)
- [Continuation and extension of Project 64](https://github.com/Project-64/reloaded)
- [Atmel ATMEGA162 to MOS 6500/1 Converter](https://github.com/go4retro/Fake6500-1)

# Building the Program and Running the Tests

Supported build platforms:
- Windows
    - Use "windows-msvc" preset in cmake/ctest commands
    - Pre-requisite installs: CMake, Microsoft Visual Studio
- Linux
    - Use "linux-gcc" preset in cmake/ctest commands
    - Pre-requisites installs: CMake, make, gcc
- Mac
    - *Note: building theoretically supported but not yet tested*
    - Use "macos-clang" preset in cmake/ctest commands
    - Pre-requisites installs: CMake, make, clang

Series of commands for a clean re-build and running of the tests.  Example shows use of linux-gcc preset.
```bash
rm -rf build/
cmake --list-presets=all
cmake --preset linux-gcc
cmake --build --preset linux-gcc
ctest --output-on-failure --preset linux-gcc
```

## Third Party Code

The following 3rd-party code is part of alphacom-font-extractor.

### Optparse

- "Optparse is a public domain, portable, reentrant, embeddable, getopt-like option parser."
- Available from <https://github.com/skeeto/optparse>
- Used `master` branch, commit ID a86877ed301d89a4eb64feb08f23af395aede2ed

### Unity

- "Unity is a Unit-Testing framework written in 100% pure ANSI C. It’s been carefully written and self-tested to be portable, working efficiently on tiny 8-bit microcontrollers to 64-bit powerhouses."
- Available from <https://www.throwtheswitch.org/unity> and <https://github.com/ThrowTheSwitch/Unity>
- Used release tab `v2.6.1`, commit ID cbcd08fa7de711053a3deec6339ee89cad5d2697