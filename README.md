# campanella

Orologio digitale con campanella, fatto alle superiori (2012-2013): un PIC18F458 tiene l'ora, la mostra su un
display LCD 4x20 e riceve comandi dalla seriale RS232. Programmato in C con il compilatore CCS e simulato
in Proteus ISIS.

| File | Cosa contiene |
|---|---|
| `Campanella2.c`, `Campanella2.h` | il programma e la configurazione del PIC |
| `Campanella2.hex` | il firmware compilato |
| `Orologio Digitale.DSN`, `.PWI` | lo schema per la simulazione in Proteus |
| `na_RS232VT.c`, `na_RS232VTf.c` | libreria di ricezione seriale |

**Per compilare** servono i file del compilatore CCS non inclusi qui, perché la loro licenza non ne permette la
ridistribuzione: l'header del PIC (`18F458.h`) e il driver del display LCD 4x20 (`na_lcd4x20D2Free.c`,
derivato dall'esempio CCS).

## Autori

Andrea Barbato; le librerie con prefisso `na_` sono di Nicola Amoroso.
