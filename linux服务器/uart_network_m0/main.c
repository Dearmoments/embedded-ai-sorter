#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>         /* See NOTES */
#include <sys/socket.h>
#include <pthread.h>

#include "uart.h"

#define MAX_SZ 10

void *do_client_handler(void *arg);

int main(int argc,char *argv[])
{
	int rcv_bytes = 0;
	int uart_fd;	
	int sfd;
	char cmd;
	int err;

	//1.创建套接字
    sfd = socket(AF_INET,SOCK_STREAM,0);
    if (sfd == -1) 
    {   
        perror("socket()");
        exit(EXIT_FAILURE);
    }   
	
	 //2.绑定ip地址与端口号
    struct sockaddr_in svr_addr;
    bzero(&svr_addr,sizeof(struct sockaddr_in));
    svr_addr.sin_family = AF_INET;
    svr_addr.sin_port = htons(atoi(argv[2]));//进行字节序的转换
    svr_addr.sin_addr.s_addr = inet_addr(argv[1]);

    if (bind(sfd,(const struct sockaddr *)&svr_addr,sizeof(struct sockaddr)) < 0)
    {
        perror("bind()");
        exit(EXIT_FAILURE);
    }

	//3.创建监听队列
    if (listen(sfd,MAX_SZ) < 0)
    {
        perror("listen()");
        exit(EXIT_FAILURE);
    }


	//4.接收客户端的连接请求
    int cfd;
    struct sockaddr_in cli_addr;//记录客户端的地址信息
    bzero(&cli_addr,sizeof(struct sockaddr_in));
    socklen_t len = sizeof(struct sockaddr_in);

    cfd = accept(sfd,(struct sockaddr *)&cli_addr,&len);
    if (cfd == -1)
    {
        perror("accept()");
        exit(EXIT_FAILURE);
    }
	
	//打印客户端的 ip 地址与端口号
	printf("ip : %s ,port : %d\n",inet_ntoa(cli_addr.sin_addr),ntohs(cli_addr.sin_port));
	
	
	//打开串口
	uart_fd = uart_open("/dev/ttyUSB0");
	
	//串口初始化,设置波特率,8个数据位,1个停止位,没有校验
	uart_init(uart_fd,115200,0,8,1,'N');

	// //创建子线程,用于循环接收温度数据
	// pthread_t tid;
	// pthread_create(&tid,NULL,do_client_handler,(void *)&fdi);
	
	// //分离线程,让系统能够自动释放资源
	// pthread_detach(tid);
	
	char buf[1024];

	while(1)
	{
		  rcv_bytes = recv(cfd,buf,1,0);
    	  if (rcv_bytes == -1)
    	  {
        	perror("recv()");
        	exit(EXIT_FAILURE);
    	  }
		  else if (rcv_bytes == 0)//当接受的字节数为0时,则表示断开
		  {
			printf("The client is offline.\n");
        	exit(EXIT_FAILURE);
		  }
		  cmd = buf[0];
		  printf("command : %c\n",cmd);
		  
		  uart_send(uart_fd,&cmd,1);//通过串口将指令发送给 LPC11C14
	}

	return 0;
}

// //线程执行函数
// void *do_client_handler(void *arg)
// {
// 	struct fd_info fdi = *(struct fd_info *)arg;

// 	char buf[6] = {0};

//    for(;;)
//    {
//    		//接收LPC11C14 开发板的温度数据
// 		uart_recv(fdi.uart_fd,buf,7,1);
// 		strcpy(buf,"h304");
// 		printf("光照 : %s\n",buf);

// 		buf[6] = '\0';
// 		send(fdi.cli_fd,buf,7,0);//将数据通过网络发送给 android app
// 	}	
// }

