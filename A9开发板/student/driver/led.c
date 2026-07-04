#define DAT_OFFSET 4

// �����ṹ��ȷ��LED�Ĵ�����ַ�Ѿ�����
struct led_des
{
	int pin;
	int addr;
};

// ������Ҫ������GPIO�ĵ�ַ��ƫת��λ
struct led_des leds[] = {
	{0, 0xFFFFFFFF}, // ռλԪ��
	{7, 0x11000C40},
	{0, 0x11000C20},
	{4, 0x11000C60},
	{5, 0x11000C60},
};

void led_init(int num)
{
	int *p;
	p = (int *)leds[num].addr;
	*p &= ~(0xf << (4 * leds[num].pin));
	*p |= (0x1 << (4 * leds[num].pin));

	return;
}

void led_on(int num)
{
	int *p;
	p = (int *)(leds[num].addr + DAT_OFFSET);
	*p |= (1 << leds[num].pin);

	return;
}

void led_off(int num)
{
	int *p;
	p = (int *)(leds[num].addr + DAT_OFFSET);
	*p &= ~(1 << leds[num].pin);

	return;
}

void water_flower_led(int num)
{
	int i = 0;

	for (i = 0; i <= num; i++)
	{
		led_init(i);
		led_on(i);
	}

	while (1)
	{
		for (i = 0; i < num; i++)
		{
			led_on(i);
			delay_ms(200);
			led_off(i);
			delay_ms(200);
		}
	}
}
