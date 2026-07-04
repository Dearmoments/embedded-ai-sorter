int main(void)
{
	extern void play_music();

	char data;
	
    uart_init();
	

while (1){
	data = uart_recv();
	switch (data)
	{
		case '1':
		play_music(); break;
	}
}	

	

	return 0;
}