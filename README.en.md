# campanella

[Italiano](README.md) · English

Digital clock with the school bell, made in high school in 2013. In the Proteus schematic
`Orologio Digitale.DSN` a network of logic ICs counts the hours and shows them on 7-segment displays; a
PIC18F458 reads the hour from the decoder outputs and, at every change of hour between 8 and 14, rings the bell,
writes on the 4x20 LCD which lesson period is starting and sends the hour over the RS232 serial port. The
program is in C for the CCS compiler.

## How it works

The PIC doesn't keep time by itself: it reads the hour already decoded, with one line for each value of each
digit.

| Digit | Value | PIC pin |
|---|---|---|
| units | 0, 1, 2, 3, 4, 5 | RA0, RA1, RA2, RA3, RA4, RA5 |
| units | 6, 7, 8, 9 | RB6, RB0, RB1, RB2 |
| tens | 0, 10, 20 | RB3, RB4, RB5 |

Every time the hour changes (and once at power-on) the PIC:

1. writes the hour to the serial port as a decimal number, with no separators (9600 baud, 8 bits, no parity);
2. if the hour is between 8 and 14, sends a 15 ms pulse on RC0, the bell, and updates the display.

| Hour | Display row 3 | Message on row 2 (for 100 ms) |
|---|---|---|
| 8 | `Prima Ora` | `Entrata!` |
| 9 | `Seconda Ora` | |
| 10 | `Terza Ora` | |
| 11 | `Quarta Ora` | |
| 12 | `Quinta Ora` | |
| 13 | `Sesta  Ora` | |
| 14 | cleared | `Uscita!` |

The `na_RS232VTf.c` library collects the characters arriving from the serial port in a queue (RDA interrupt)
and provides `dataRx()`, which reads a number terminated by Enter. In the program it was used only by an
"alarm", now commented out: with RB7 high it would have read an hour from the serial port and rung the bell
when the current hour matched it. As it stands, the serial port is only used for transmitting.

## Hardware

From the code (`Campanella2.h`, `Campanella2.c`):

| Part | Details |
|---|---|
| microcontroller | PIC18F458, 10 MHz crystal (HS fuse) |
| display | 4x20 alphanumeric LCD |
| serial | RS232 on RC6 (TX) and RC7 (RX), 9600 baud |
| inputs | hour digits on PORTA and PORTB, as in the table above |
| output | bell on RC0 |

In the Proteus schematic, besides the PIC (set to 10 MHz) and the 20x4 LCD (LM044L), there are 74107 JK
flip-flops, 4028 (BCD → 1-of-10) and 4511 (BCD → 7-segment) decoders, the 7-segment displays, logic gates, a
buzzer and two clock generators, at 1 Hz and at 10 kHz.

## Simulation in Proteus

1. Open `Orologio Digitale.DSN` in Proteus ISIS (`Orologio Digitale.PWI` keeps the workspace).
2. In the schematic the PIC points to `Campanella2.cof`, the CCS debug output, which is not in the repository:
   double-click the PIC and choose `Campanella2.hex` as the *Program File*. Alternatively, compiling with CCS
   in the same folder also produces the `.cof`.
3. Start the simulation. To see what comes out of the serial port you can connect Proteus's Virtual Terminal
   to RC6, set to 9600 baud.

## Compiling

You need the CCS C compiler (PCH, for the PIC18s). There is no project file: you compile `Campanella2.c`,
which includes `Campanella2.h`. Some files are missing, left out on purpose because their license does not
allow redistribution:

| File | What it is | Where it comes from |
|---|---|---|
| `18F458.h` | PIC header | CCS installation, `Devices` folder |
| `string.h`, `stdlib.h` | CCS standard libraries | CCS installation, `Drivers` folder |

The 4x20 LCD driver, on the other hand, is included: `na_lcd4x20D2Free.c` was rewritten from scratch in 2026,
with the same functions (`lcd_init()`, `lcd_putc()`, `lcd_gotoxy()`) and the same connections. "D2Free" means
that the display's R/W pin is tied to ground and pin RD2 stays free.

## Files

| File | What it contains |
|---|---|
| `Campanella2.c` | the program |
| `Campanella2.h` | PIC, fuses, clock and serial port |
| `Campanella2.hex` | the compiled firmware |
| `Orologio Digitale.DSN`, `Orologio Digitale.PWI` | the schematic for the Proteus simulation |
| `na_lcd4x20D2Free.c` | 4x20 LCD on port D (E on RD0, RS on RD1, data on RD4-RD7, R/W tied to ground) |
| `na_RS232VTf.c` | serial reception with a circular buffer; reads decimal numbers (`atof`) and is the one in use |
| `.github/workflows/segreti.yml` | automatic check (gitleaks) that no secrets end up in the repository |

## Authors

- **Andrea Barbato**: the program (`Campanella2.c` has no header naming its author).
- **Nicola Amoroso**: the serial library `na_RS232VTf.c`. Its receive queue was rewritten in 2026: the 2012
  one was based on the CCS compiler's `ex_Sisr.c` example, which cannot be redistributed. For the same reason,
  in 2026 the display driver `na_lcd4x20D2Free.c` was rewritten from scratch; at the time it was the CCS
  example LCD driver adapted to the 4x20 display.

## History

The project dates from 2013: the `.hex` was compiled on 17 May 2013. Nicola Amoroso's serial library is older: its header carries the year 2012.
In 2026 the project arrived on GitHub as it was, except for the serial receive queue and the display driver,
rewritten from scratch because they were derived from CCS examples.

## License

License: to be decided with the other authors. For now the repository has no license file.
