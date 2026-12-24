
#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/pin_map.h"
#include "driverlib/uart.h"
#include "driverlib/adc.h"

#define LCD_PORT  GPIO_PORTB_BASE
#define LCD_RS    GPIO_PIN_0
#define LCD_E     GPIO_PIN_1
#define LCD_DATA  (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)

#define BAUD      9600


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
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB)) {}
    GPIOPinTypeGPIOOutput(LCD_PORT, LCD_RS | LCD_E | LCD_DATA);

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
}


void UART_Yazi(const char *s)
{
    while (*s != '\0')
    {
        UARTCharPut(UART0_BASE, *s);
        s++;
    }
}



void ADC_Baslat(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_ADC0);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOE);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_ADC0)) {}
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOE)) {}

    GPIOPinTypeADC(GPIO_PORTE_BASE, GPIO_PIN_3);


    ADCSequenceConfigure(ADC0_BASE, 1, ADC_TRIGGER_PROCESSOR, 0);
    ADCSequenceStepConfigure(ADC0_BASE, 1, 0, ADC_CTL_CH0);
    ADCSequenceStepConfigure(ADC0_BASE, 1, 1, ADC_CTL_CH0);
    ADCSequenceStepConfigure(ADC0_BASE, 1, 2, ADC_CTL_CH0);
    ADCSequenceStepConfigure(ADC0_BASE, 1, 3, ADC_CTL_CH0|ADC_CTL_IE|ADC_CTL_END);
    ADCSequenceEnable(ADC0_BASE, 1);
}


uint32_t ADC_Oku(void)
{
    uint32_t dizi[4];

    ADCIntClear(ADC0_BASE, 1);
    ADCProcessorTrigger(ADC0_BASE, 1);
    while (ADCIntStatus(ADC0_BASE, 1, 0) == 0)
    {
    }
    ADCSequenceDataGet(ADC0_BASE, 1, dizi);

    return (dizi[0] + dizi[1] + dizi[2] + dizi[3] + 2) / 4;
}


void Sayi_Yaz(char *s, uint32_t sayi, uint8_t basamak, bool bosluk)
{
    int8_t i;

    for (i = basamak - 1; i >= 0; i--)
    {
        s[i] = '0' + sayi % 10;
        sayi = sayi / 10;
    }
    for (i = 0; bosluk && i < basamak - 1 && s[i] == '0'; i++)
    {
        s[i] = ' ';
    }
}



int main(void)
{
    uint32_t adc;
    uint32_t sicaklik10;
    char satir1[] = "ADC:    ";
    char satir2[] = "SICAKLIK:    . C";

    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ |
                   SYSCTL_OSC_MAIN);

    LCD_Baslat();
    UART_Baslat();
    ADC_Baslat();

    while (1)
    {
        adc = ADC_Oku();


        sicaklik10 = adc * 3300 / 4096;

        Sayi_Yaz(&satir1[4], adc, 4, false);
        Sayi_Yaz(&satir2[10], sicaklik10 / 10, 3, true);
        satir2[14] = '0' + sicaklik10 % 10;

        LCD_Git(1, 0);
        LCD_Yazi(satir1);
        LCD_Git(2, 0);
        LCD_Yazi(satir2);

        UART_Yazi(satir1);
        UART_Yazi("  ");
        UART_Yazi(satir2);
        UART_Yazi("\n");

        bekle_ms(500);
    }
}
