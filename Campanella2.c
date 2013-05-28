#include <Campanella2.h>    //Non copiare questa riga di codice
/* =============================================================================
       Copiare le righe di codice sottoriportate nel file "mioprogetto.c"
============================================================================= */
#include <na_lcd4x20D2Free.c>
#include <string.h>
#include <na_RS232VTf.c>     //Libreria ricezione seriale RS232

void main() {
//Le tue variabili qui
int8 ora01, ora10, ora, oraX, sveglia;
// ================================================================ System Setup
  setup_timer_3(T3_DISABLED | T3_DIV_BY_1);
//  setup_low_volt_detect(FALSE);
  clear_interrupt(INT_RDA);
  enable_interrupts(INT_RDA);
  enable_interrupts(GLOBAL);
  lcd_init();                             //Init display LCD
  delay_ms(10);                           //Delay 10 ms
// ============================================================ System Setup end
// =============================== TODO USER CODE ==============================
ora=25;
while(TRUE) {

//INSERIRE IN UNA FUNZIONE!!
//Controllo ora
oraX=ora;
if(input(pin_a0))
ora01=0;

if(input(pin_a1))
ora01=1;

if(input(pin_a2))
ora01=2;
 
if(input(pin_a3))
ora01=3;
  
if(input(pin_a4))
ora01=4;
 
if(input(pin_a5))
ora01=5;
  
if(input(pin_b6))
ora01=6;

if(input(pin_b0))
ora01=7;

if(input(pin_b1))
ora01=8;

if(input(pin_b2))
ora01=9;

if(input(pin_b3))
ora10=00;

if(input(pin_b4))
ora10=10;

if(input(pin_b5))
ora10=20;

ora=ora10+ora01;
//FINE FUNZIONE


if(ora!=oraX){ 
printf("%u",ora);
//SVEGLIA 
/*
if(input(pin_b7)){
sveglia=dataRx();
if(sveglia==ora) {
output_high(pin_c0);
delay_ms(15);
output_low(pin_c0);
}
}
*/
if((ora>7)&&(ora<15)) {
output_high(pin_c0);
delay_ms(15);
output_low(pin_c0);
switch(ora) {
   //Inserire costanti E&U
   case 8: 
   lcd_gotoxy(2,2);
   printf(lcd_putc,"Entrata!");
   lcd_gotoxy(7,3);
   printf(lcd_putc,"Prima Ora  ");
   delay_ms(100);
   lcd_gotoxy(2,2);
   printf(lcd_putc,"        ");
   break;
   
   case 9:
   lcd_gotoxy(7,3);
   printf(lcd_putc,"Seconda Ora");
   break;
   
   case 10:
   lcd_gotoxy(7,3);
   printf(lcd_putc,"Terza Ora  ");
   break;
   
   case 11:
   lcd_gotoxy(7,3);
   printf(lcd_putc,"Quarta Ora ");
   break;
   
   case 12:
   lcd_gotoxy(7,3);
   printf(lcd_putc,"Quinta Ora ");
   break;
   
   case 13:
   lcd_gotoxy(7,3);
   printf(lcd_putc,"Sesta  Ora ");
   break;
   
   case 14:
   lcd_gotoxy(2,2);
   printf(lcd_putc,"Uscita!");
   lcd_gotoxy(7,3);
   printf(lcd_putc,"           ");
   delay_ms(100);
   lcd_gotoxy(2,2);
   printf(lcd_putc,"       ");
   break;
}
}
}
}


}
