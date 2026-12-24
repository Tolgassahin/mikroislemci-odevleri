
#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "inc/hw_gpio.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/timer.h"
#include "driverlib/interrupt.h"

#define LCD_PORT  GPIO_PORTB_BASE
#define LCD_RS    GPIO_PIN_0
#define LCD_E     GPIO_PIN_1
#define LCD_DATA  (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)

#define SW1       GPIO_PIN_4
#define SW2       GPIO_PIN_0

const char derleme_saati[] = __TIME__;

volatile bool saniye_gecti = false;

void bekle_ms(uint32_t ms) { SysCtlDelay((SysCtlClockGet() / 3000) * ms); }

void LCD_Yarim(uint8_t veri)
{
    GPIOPinWrite(LCD_PORT, LCD_DATA, veri & 0xF0);
    GPIOPinWrite(LCD_PORT, LCD_E, LCD_E);
    SysCtlDelay(40);
    GPIOPinWrite(LCD_PORT, LCD_E, 0);
    bekle_ms(1);
}

void LCD_Komut(uint8_t komut)
{
    GPIOPinWrite(LCD_PORT, LCD_RS, 0);
    LCD_Yarim(komut & 0xF0);
    LCD_Yarim(komut << 4);
}

void LCD_Karakter(char c)
{
    GPIOPinWrite(LCD_PORT, LCD_RS, LCD_RS);
    LCD_Yarim(c & 0xF0);
    LCD_Yarim(c << 4);
}

void LCD_Temizle(void)
{
    LCD_Komut(0x01);
    bekle_ms(2);
}

void LCD_Git(uint8_t satir, uint8_t sutun)
{
    if (satir == 1)
    {
        LCD_Komut(0x80 + sutun);
    }
    else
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

void LCD_Baslat(void)
{
    GPIOPinWrite(LCD_PORT, LCD_RS | LCD_E, 0);
    bekle_ms(20);

    LCD_Yarim(0x30);
    bekle_ms(5);
    LCD_Yarim(0x30);
    bekle_ms(5);
    LCD_Yarim(0x30);
    bekle_ms(5);
    LCD_Yarim(0x20);

    LCD_Komut(0x28);
    LCD_Komut(0x0C);
    LCD_Komut(0x06);
    LCD_Temizle();
}

void Iki_Basamak_Yaz(uint8_t sayi)
{
    LCD_Karakter('0' + sayi / 10);
    LCD_Karakter('0' + sayi % 10);
}

uint8_t Iki_Basamak_Oku(const char *s)
{
    return (s[0] - '0') * 10 + (s[1] - '0');
}

void Saati_Yaz(uint8_t saat, uint8_t dakika, uint8_t saniye)
{
    LCD_Git(1, 0);
    Iki_Basamak_Yaz(saat);
    LCD_Karakter(':');
    Iki_Basamak_Yaz(dakika);
    LCD_Karakter(':');
    Iki_Basamak_Yaz(saniye);
}

void Buton_Baslat(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOF)) {}

    HWREG(GPIO_PORTF_BASE + GPIO_O_LOCK) = GPIO_LOCK_KEY;
    HWREG(GPIO_PORTF_BASE + GPIO_O_CR) |= SW2;
    HWREG(GPIO_PORTF_BASE + GPIO_O_LOCK) = 0;

    GPIOPinTypeGPIOInput(GPIO_PORTF_BASE, SW1 | SW2);
    GPIOPadConfigSet(GPIO_PORTF_BASE, SW1 | SW2, GPIO_STRENGTH_2MA,
                     GPIO_PIN_TYPE_STD_WPU);
}

uint8_t Yeni_Basilan(void)
{
    static uint8_t onceki = 0;
    uint8_t simdiki;
    uint8_t yeni;

    simdiki = ~GPIOPinRead(GPIO_PORTF_BASE, SW1 | SW2) & (SW1 | SW2);
    yeni = simdiki & ~onceki;
    onceki = simdiki;
    return yeni;
}

void Timer0_Kesme(void)
{
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    saniye_gecti = true;
}

void Timer_Baslat(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER0);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER0)) {}

    TimerConfigure(TIMER0_BASE, TIMER_CFG_PERIODIC);
    TimerLoadSet(TIMER0_BASE, TIMER_A, SysCtlClockGet() - 1);
    TimerIntRegister(TIMER0_BASE, TIMER_A, Timer0_Kesme);
    TimerIntEnable(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    IntMasterEnable();
    TimerEnable(TIMER0_BASE, TIMER_A);
}

int main(void)
{
    uint8_t saat;
    uint8_t dakika;
    uint8_t saniye;
    uint8_t buton;

    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ |
                   SYSCTL_OSC_MAIN);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB)) {}
    GPIOPinTypeGPIOOutput(LCD_PORT, LCD_RS | LCD_E | LCD_DATA);

    saat   = Iki_Basamak_Oku(&derleme_saati[0]);
    dakika = Iki_Basamak_Oku(&derleme_saati[3]);
    saniye = Iki_Basamak_Oku(&derleme_saati[6]);

    Buton_Baslat();
    LCD_Baslat();
    Saati_Yaz(saat, dakika, saniye);
    Timer_Baslat();

    while (1)
    {
        if (saniye_gecti)
        {
            saniye_gecti = false;

            saniye++;
            if (saniye == 60)
            {
                saniye = 0;
                dakika++;
            }
            if (dakika == 60)
            {
                dakika = 0;
                saat++;
            }
            if (saat == 24)
            {
                saat = 0;
            }

            Saati_Yaz(saat, dakika, saniye);
        }

        buton = Yeni_Basilan();
        if (buton & SW1)
        {
            saat = (saat + 1) % 24;
        }
        if (buton & SW2)
        {
            dakika = (dakika + 1) % 60;
            saniye = 0;
        }
        if (buton)
        {
            Saati_Yaz(saat, dakika, saniye);
        }

        bekle_ms(20);
    }
}
