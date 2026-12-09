# campanella

Italiano · [English](README.en.md)

Orologio digitale con la campanella della scuola, fatto alle superiori nel 2013. Nello schema Proteus
`Orologio Digitale.DSN` una rete di integrati logici conta le ore e le mostra su display a 7 segmenti; un
PIC18F458 legge l'ora dalle uscite dei decoder e, a ogni cambio d'ora fra le 8 e le 14, suona la campanella,
scrive sul display LCD 4x20 quale ora di lezione comincia e manda l'ora sulla seriale RS232. Il programma è in
C per il compilatore CCS.

## Come funziona

Il PIC non conta il tempo da solo: legge l'ora già decodificata, con una linea per ogni valore di ciascuna cifra.

| Cifra | Valore | Pin del PIC |
|---|---|---|
| unità | 0, 1, 2, 3, 4, 5 | RA0, RA1, RA2, RA3, RA4, RA5 |
| unità | 6, 7, 8, 9 | RB6, RB0, RB1, RB2 |
| decine | 0, 10, 20 | RB3, RB4, RB5 |

Ogni volta che l'ora cambia (e una volta all'accensione) il PIC:

1. scrive l'ora sulla seriale come numero decimale, senza separatori (9600 baud, 8 bit, nessuna parità);
2. se l'ora è fra 8 e 14, dà un impulso di 15 ms su RC0, la campanella, e aggiorna il display.

| Ora | Riga 3 del display | Messaggio sulla riga 2 (per 100 ms) |
|---|---|---|
| 8 | `Prima Ora` | `Entrata!` |
| 9 | `Seconda Ora` | |
| 10 | `Terza Ora` | |
| 11 | `Quarta Ora` | |
| 12 | `Quinta Ora` | |
| 13 | `Sesta  Ora` | |
| 14 | cancellata | `Uscita!` |

La libreria `na_RS232VTf.c` raccoglie in una coda i caratteri che arrivano dalla seriale (interrupt RDA) e ha
`dataRx()`, che legge un numero terminato da Invio. Nel programma la usava solo una "sveglia", oggi commentata:
con RB7 alto avrebbe letto un'ora dalla seriale e suonato la campanella quando l'ora corrente era quella. Così
com'è, la seriale serve solo a trasmettere.

## Hardware

Dal codice (`Campanella2.h`, `Campanella2.c`):

| Parte | Dettagli |
|---|---|
| microcontrollore | PIC18F458, quarzo 10 MHz (fuse HS) |
| display | LCD 4x20 alfanumerico |
| seriale | RS232 su RC6 (TX) e RC7 (RX), 9600 baud |
| ingressi | cifre dell'ora su PORTA e PORTB, come nella tabella sopra |
| uscita | campanella su RC0 |

Nello schema Proteus, oltre al PIC (impostato a 10 MHz) e al display LCD 20x4 (LM044L), ci sono i flip-flop
JK 74107, i decoder 4028 (BCD → 1 di 10) e 4511 (BCD → 7 segmenti), i display a 7 segmenti, porte logiche,
un buzzer e due generatori di clock, a 1 Hz e a 10 kHz.

## Simulazione in Proteus

1. Aprire `Orologio Digitale.DSN` in Proteus ISIS (`Orologio Digitale.PWI` conserva l'area di lavoro).
2. Nello schema il PIC punta a `Campanella2.cof`, l'uscita di debug di CCS, che non è nel repository: fare
   doppio clic sul PIC e scegliere `Campanella2.hex` come *Program File*. In alternativa, compilando con CCS
   nella stessa cartella si ottiene anche il `.cof`.
3. Avviare la simulazione. Per vedere cosa esce dalla seriale si può collegare a RC6 il Virtual Terminal di
   Proteus, impostato a 9600 baud.

## Compilazione

Serve il compilatore CCS C (PCH, per i PIC18). Non c'è un file di progetto: si compila `Campanella2.c`, che
include `Campanella2.h`. Mancano alcuni file, lasciati fuori di proposito perché la loro licenza non ne permette
la ridistribuzione:

| File | Cosa è | Da dove viene |
|---|---|---|
| `18F458.h` | header del PIC | installazione di CCS, cartella `Devices` |
| `string.h`, `stdlib.h` | librerie standard di CCS | installazione di CCS, cartella `Drivers` |

Il driver del display LCD 4x20 invece c'è: `na_lcd4x20D2Free.c` è stato riscritto da zero nel 2026, con le stesse
funzioni (`lcd_init()`, `lcd_putc()`, `lcd_gotoxy()`) e gli stessi collegamenti. "D2Free" vuol dire che R/W del
display va a massa e il pin RD2 resta libero.

## File

| File | Cosa contiene |
|---|---|
| `Campanella2.c` | il programma |
| `Campanella2.h` | PIC, fuse, clock e seriale |
| `Campanella2.hex` | il firmware compilato |
| `Orologio Digitale.DSN`, `Orologio Digitale.PWI` | lo schema per la simulazione in Proteus |
| `na_lcd4x20D2Free.c` | display LCD 4x20 su porta D (E su RD0, RS su RD1, dati su RD4-RD7, R/W a massa) |
| `na_RS232VTf.c` | ricezione seriale con buffer circolare; legge numeri con la virgola (`atof`) ed è quella usata |
| `.github/workflows/segreti.yml` | controllo automatico (gitleaks) che nel repository non finiscano segreti |

## Autori

- **Andrea Barbato**: il programma (`Campanella2.c` non ha un'intestazione con l'autore).
- **Nicola Amoroso**: la libreria seriale `na_RS232VTf.c`. La sua coda di ricezione è stata riscritta nel
  2026: quella del 2012 riprendeva l'esempio `ex_Sisr.c` del compilatore CCS, che non si può ridistribuire.
  Per lo stesso motivo nel 2026 è stato riscritto da zero il driver del display `na_lcd4x20D2Free.c`, che
  all'epoca era il driver LCD d'esempio di CCS adattato al display 4x20.

## Storia

Il progetto è del 2013: il `.hex` è stato compilato il 17 maggio 2013. La libreria seriale di Nicola Amoroso è più vecchia: la sua intestazione porta il 2012.
Nel 2026 il progetto è arrivato su GitHub così com'era, tranne la coda di ricezione seriale e il driver del
display, riscritti da zero perché derivati da esempi di CCS.

## Licenza

Licenza: da definire con gli altri autori. Per ora il repository non ha un file di licenza.
