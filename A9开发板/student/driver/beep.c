#include "exynos_4412.h"
#include "exynos_setup.h"

void beep_init(int TCNT, int TCMT)
{
    SET_GPIO_MODE(GPD0.CON, 0, 0x2);

    // 给时钟信号二级分频
    PWM.TCFG0 = PWM.TCFG0 & ~(0xff << 0);
    PWM.TCFG0 = PWM.TCFG0 | (199 << 0);

    PWM.TCFG1 = PWM.TCFG1 & ~(0xf << 0);
    PWM.TCFG1 = PWM.TCFG1 | (0x1 << 0);

    // 确定计数器和比较器
    PWM.TCNTB0 = TCNT;
    PWM.TCMPB0 = TCMT;

    // 让定时器工作，发出时钟信号
    PWM.TCON = PWM.TCON | (1 << 1);
    PWM.TCON = PWM.TCON & ~(1 << 1);
}

// 蜂鸣器响
void beep_start()
{
    PWM.TCON = PWM.TCON | (1 << 0) | (1 << 3);
}

// 蜂鸣器静
void beep_stop()
{
    PWM.TCON = PWM.TCON & ~(1 << 0);
}

void delay_ms(int ms)
{
    int i = 0, j = 0;

    while (ms--)
    {
        for (i = 0; i < 5; i++)
            for (j = 0; j < 514; j++)
            {
                ;
            }
    }

    return;
}

void beep_test()
{
    beep_init(629, 315);

    while (1)
    {
        beep_start();
        delay_ms(200);
        beep_stop();
        delay_ms(200);
    }
}