#include "exynos_4412.h"
#include "exynos_setup.h"

void uart_init()
{
    SET_GPIO_MODE(GPA1.CON, 0, 0x2);
    SET_GPIO_MODE(GPA1.CON, 1, 0x2);

    UART2.ULCON2 = 0x3;
    UART2.UCON2 = 0x5;
    UART2.UBRDIV2 = 53;
    UART2.UFRACVAL2 = 4;
}

void uart_send(char data)
{
    int flag;

    UART2.UTXH2 = data;

    do
    {
        flag = UART2.UTRSTAT2 & (1 << 2);
    } while (flag == 0);
}

char uart_recv(void)
{
    int flag;

    do
    {
        flag = UART2.UTRSTAT2 & (1 << 0);
    } while (flag == 0);

    return (UART2.URXH2 & 0xff);
}

void uart_play()
{
    char data;
    uart_init();

    while (1)
    {
        data = uart_recv();
        play_tone(data - '0', 2);
        uart_send(data);
    }
}