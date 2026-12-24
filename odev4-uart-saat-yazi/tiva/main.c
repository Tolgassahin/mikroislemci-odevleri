#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "inc/hw_ints.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/pin_map.h"
#include "driverlib/uart.h"
#include "driverlib/timer.h"
#include "driverlib/interrupt.h"

#define LCD_PORT  GPIO_PORTB_BASE
#define LCD_RS    GPIO_PIN_0
#define LCD_E     GPIO_PIN_1
#define LCD_DATA  (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)

#define BAUD      9600
#define YAZI_MAX  16


#define BEKLE     0
#define SAAT_AL   1
#define YAZI_AL   2


volatile bool saniye_gecti = false;
volatile bool saat_geldi = false;
volatile bool yazi_geldi = false;
volatile char gelen_saat[8];
volatile char gelen_yazi[YAZI_MAX + 1];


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

bool Rakam_Mi(char c)
{
    return (c >= '0' && c <= '9');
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

void Alt_Satira_Yaz(const char *s)
{
    uint8_t i = 0;

    LCD_Git(2, 0);
    while (s[i] != '\0' && i < YAZI_MAX)
    {
        LCD_Karakter(s[i]);
        i++;
    }
    while (i < YAZI_MAX)
    {
        LCD_Karakter(' ');
        i++;
    }
}

void Karakter_Isle(char c)
{
    static uint8_t durum = BEKLE;
    static uint8_t sira = 0;
    static char yazi[YAZI_MAX + 1];
    uint8_t i;

    if (durum == BEKLE)
    {
        if (c == '#')
        {
            durum = SAAT_AL;
            sira = 0;
        }
        else if (c == '*')
        {
            durum = YAZI_AL;
            sira = 0;
        }
    }
    else if (durum == SAAT_AL)
    {
        gelen_saat[sira] = c;
        sira++;
        if (sira == 8)
        {
            saat_geldi = true;
            durum = BEKLE;
        }
    }
    else
    {
        if (c == '\n' || c == '\r')
        {
            yazi[sira] = '\0';
            for (i = 0; i <= sira; i++)
            {
                gelen_yazi[i] = yazi[i];
            }
            yazi_geldi = true;
            durum = BEKLE;
        }
        else if (sira < YAZI_MAX)
        {
            yazi[sira] = c;
            sira++;
        }
    }
}

void UART0_Kesme(void)
{
    uint32_t durum;

    durum = UARTIntStatus(UART0_BASE, true);
    UARTIntClear(UART0_BASE, durum);

    while (UARTCharsAvail(UART0_BASE))
    {
        Karakter_Isle((char)UARTCharGetNonBlocking(UART0_BASE));
    }
}

void UART_Baslat(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_UART0)) {}
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOA)) {}

    GPIOPinConfigure(GPIO_PA0_U0RX);
    GPIOPinConfigure(GPIO_PA1_U0TX);
    GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_0 | GPIO_PIN_1);

    UARTConfigSetExpClk(UART0_BASE, SysCtlClockGet(), BAUD,
                        UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE |
                        UART_CONFIG_PAR_NONE);

    UARTIntRegister(UART0_BASE, UART0_Kesme);
    UARTIntEnable(UART0_BASE, UART_INT_RX | UART_INT_RT);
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
    TimerEnable(TIMER0_BASE, TIMER_A);
}



int main(void)
{
    uint8_t saat = 0;
    uint8_t dakika = 0;
    uint8_t saniye = 0;
    char s[8];
    char yazi[YAZI_MAX + 1];
    uint8_t i;

    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ |
                   SYSCTL_OSC_MAIN);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB)) {}
    GPIOPinTypeGPIOOutput(LCD_PORT, LCD_RS | LCD_E | LCD_DATA);

    LCD_Baslat();
    Saati_Yaz(saat, dakika, saniye);

    UART_Baslat();
    Timer_Baslat();
    IntMasterEnable();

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

        if (saat_geldi)
        {
            IntMasterDisable();
            for (i = 0; i < 8; i++)
            {
                s[i] = gelen_saat[i];
            }
            saat_geldi = false;
            IntMasterEnable();

            if (Rakam_Mi(s[0]) && Rakam_Mi(s[1]) && s[2] == ':' &&
                Rakam_Mi(s[3]) && Rakam_Mi(s[4]) && s[5] == ':' &&
                Rakam_Mi(s[6]) && Rakam_Mi(s[7]) &&
                Iki_Basamak_Oku(&s[0]) < 24 &&
                Iki_Basamak_Oku(&s[3]) < 60 &&
                Iki_Basamak_Oku(&s[6]) < 60)
            {
                saat   = Iki_Basamak_Oku(&s[0]);
                dakika = Iki_Basamak_Oku(&s[3]);
                saniye = Iki_Basamak_Oku(&s[6]);
                Saati_Yaz(saat, dakika, saniye);
            }
        }

        if (yazi_geldi)
        {
            IntMasterDisable();
            for (i = 0; i <= YAZI_MAX; i++)
            {
                yazi[i] = gelen_yazi[i];
            }
            yazi_geldi = false;
            IntMasterEnable();

            Alt_Satira_Yaz(yazi);
        }
    }
}
