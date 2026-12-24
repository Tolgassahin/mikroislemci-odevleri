#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"

#define LCD_PORT    GPIO_PORTB_BASE
#define LCD_RS      GPIO_PIN_0
#define LCD_E       GPIO_PIN_1
#define LCD_DATA    (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)


void bekle_ms(uint32_t ms)
{
    SysCtlDelay((SysCtlClockGet() / 3000) * ms);
}


void LCD_Yarim(uint8_t veri)
{
    GPIOPinWrite(LCD_PORT, LCD_DATA, veri & 0xF0);
    GPIOPinWrite(LCD_PORT, LCD_E, LCD_E);
    bekle_ms(1);
    GPIOPinWrite(LCD_PORT, LCD_E, 0);
    bekle_ms(1);
}


void LCD_Komut(uint8_t komut)
{
    GPIOPinWrite(LCD_PORT, LCD_RS, 0);
    LCD_Yarim(komut & 0xF0);
    LCD_Yarim((komut << 4) & 0xF0);

    if (komut == 0x01 || komut == 0x02)
    {
        bekle_ms(2);
    }
    else
    {
        bekle_ms(1);
    }
}


void LCD_Karakter(char c)
{
    GPIOPinWrite(LCD_PORT, LCD_RS, LCD_RS);
    LCD_Yarim(((uint8_t)c) & 0xF0);
    LCD_Yarim((((uint8_t)c) << 4) & 0xF0);
    bekle_ms(1);
}


void LCD_Temizle(void)
{
    LCD_Komut(0x01);
    bekle_ms(2);
}


void LCD_Baslat(void)
{
    GPIOPinWrite(LCD_PORT, LCD_RS | LCD_E | LCD_DATA, 0);


    bekle_ms(20);


    LCD_Yarim(0x30);
    bekle_ms(5);
    LCD_Yarim(0x30);
    bekle_ms(5);
    LCD_Yarim(0x30);
    bekle_ms(5);


    LCD_Yarim(0x20);
    bekle_ms(2);


    LCD_Komut(0x28);


    LCD_Komut(0x0C);


    LCD_Komut(0x06);


    LCD_Temizle();
}


void LCD_Git(uint8_t satir, uint8_t sutun)
{
    if (satir == 1)
    {
        LCD_Komut(0x80 + sutun);
    }
    else if (satir == 2)
    {
        LCD_Komut(0xC0 + sutun);
    }
}


void LCD_Yazi(const char *s)
{
    while (*s != '\0')
    {
        LCD_Karakter(*s);
        s++;
    }
}

int main(void)
    {
    int8_t pos;
    uint8_t i;


    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN);


    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB)) {}


    GPIOPinTypeGPIOOutput(LCD_PORT, LCD_RS | LCD_E | LCD_DATA);


    LCD_Baslat();


    LCD_Git(1, 1);
    LCD_Yazi("TOLGAHAN SAHIN");


    LCD_Git(2, 3);
    LCD_Yazi("B230100076");


    bekle_ms(1500);
    LCD_Komut(0x0E);
    bekle_ms(1500);
    LCD_Komut(0x0C);

    LCD_Temizle();



    while (1)
    {

        for (pos = 15; pos >= 0; pos--)
        {
            LCD_Temizle();
            LCD_Git(2, (uint8_t)pos);
            LCD_Yazi("MIKROISLEMCI");
            bekle_ms(250);
        }


        for (i = 0; i < 12; i++)
        {
            LCD_Komut(0x18);
            bekle_ms(250);
        }


        LCD_Komut(0x1C);
        bekle_ms(250);
    }
}
