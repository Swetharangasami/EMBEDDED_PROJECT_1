#pragma config FOSC = INTRC_NOCLKOUT// Oscillator Selection bits (INTOSCIO oscillator: I/O function on RA6/OSC2/CLKOUT pin, I/O function on RA7/OSC1/CLKIN)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled and can be enabled by SWDTEN bit of the WDTCON register)
#pragma config PWRTE = ON       // Power-up Timer Enable bit (PWRT enabled)
#pragma config MCLRE = ON       // RE3/MCLR pin function select bit (RE3/MCLR pin function is MCLR)
#pragma config CP = OFF         // Code Protection bit (Program memory code protection is disabled)
#pragma config CPD = OFF        // Data Code Protection bit (Data memory code protection is disabled)
#pragma config BOREN = OFF      // Brown Out Reset Selection bits (BOR disabled)
#pragma config IESO = ON        // Internal External Switchover bit (Internal/External Switchover mode is enabled)
#pragma config FCMEN = ON       // Fail-Safe Clock Monitor Enabled bit (Fail-Safe Clock Monitor is enabled)
#pragma config LVP = OFF        // Low Voltage Programming Enable bit (RB3 pin has digital I/O, HV on MCLR must be used for programming)
// CONFIG2
#pragma config BOR4V = BOR40V   // Brown-out Reset Selection bit (Brown-out Reset set to 4.0V)
#pragma config WRT = OFF

#include <xc.h>
#define _XTAL_FREQ 4000000

void lcd(char a,char b)
{
  RE0=a;
  PORTD=b;
  RE1=1;
  __delay_ms(100);
  RE1=0;
  __delay_ms(100);
}
void str(char *ptr)
{
    while(*ptr)
    {
        lcd(1,*ptr++);
    }
}
void main()
{
    PORTA=0x00;
    TRISA=0x0F;
    PORTB=0x00;
    TRISB=0x0F;
    PORTC=0x00;
    TRISC=0x00;
    PORTD=0x00;
    TRISD=0x00;
    PORTE=0X00;
    TRISE=0x00;
    ANSEL=0X00;
    ANSEL=0x00;
    ANSELH=0x00;
    lcd(0,0x38);
    lcd(0,0X0E);
    int floor;
    int sensor;
    while(1)
    {
        if(RA0==1)
        {
            floor=1;
        }
       if(RA1==1)
        {
            floor=2;

        }
        if(RA2==1)
        {
            floor=3 ;

        }
        if(RA3==1)
        {
            floor=4;

        }
         if(RB0==0)
        {
            sensor=1;
            lcd(0,0X80);
            str("FLOOR1");
        }
         if(RB1==0)
        {
           sensor=2;
            lcd(0,0X80);
           str("FLOOR2");

        }
        if(RB2==0)
        {
            sensor=3;
             lcd(0,0X80);
            str("FLOOR3");

        }
         if(RB3==0)
        {
            sensor=4;
             lcd(0,0X80);
            str("FLOOR4");

        }
        if(floor>sensor)
        {
            RC0=1;RC7=0;
        }
        if(floor<sensor)
        {
            RC0=0;RC7=1;
        }
        if(floor==sensor)
        {
            RC0=0;
            RC7=0;
        }
        }

}






