
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 8889

int main(void)
{
	    int sockfd;
	        struct sockaddr_in server_addr;

		    /* 模拟宿舍传感器数据 */
		    char message[] =
			            "ROOM=101,TEMP=26.5,HUMIDITY=60,LIGHT=ON,FAN=OFF";

		        /* 1. 创建 UDP Socket */
		        sockfd = socket(AF_INET, SOCK_DGRAM, 0);
			    if (sockfd < 0) {
				            perror("socket");
					            return 1;
						        }

			        /* 2. 设置服务器地址 */
			        memset(&server_addr, 0, sizeof(server_addr));
				    server_addr.sin_family = AF_INET;
				        server_addr.sin_port = htons(SERVER_PORT);

					    if (inet_pton(AF_INET, SERVER_IP,
								                      &server_addr.sin_addr) <= 0) {
						            perror("inet_pton");
							            close(sockfd);
								            return 1;
									        }

					        /* 3. 发送设备状态 */
					        if (sendto(sockfd, message, strlen(message), 0,
									               (struct sockaddr *)&server_addr,
										                      sizeof(server_addr)) < 0) {
							        perror("sendto");
								        close(sockfd);
									        return 1;
										    }

						    printf("智慧宿舍 UDP 客户端启动成功！\n");
						        printf("设备状态已上报：\n%s\n", message);

							    close(sockfd);
							        return 0;
}

