
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define UDP_PORT 8889
#define BUFFER_SIZE 1024

int main(void)
{
	    int sockfd;
	        struct sockaddr_in server_addr, client_addr;
		    socklen_t client_len;
		        char buffer[BUFFER_SIZE];

			    /* 1. 创建 UDP Socket */
			    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
			        if (sockfd < 0) {
					        perror("socket");
						        return 1;
							    }

				    /* 2. 设置服务器地址 */
				    memset(&server_addr, 0, sizeof(server_addr));
				        server_addr.sin_family = AF_INET;
					    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
					        server_addr.sin_port = htons(UDP_PORT);

						    /* 3. 绑定端口 */
						    if (bind(sockfd, (struct sockaddr *)&server_addr,
									                 sizeof(server_addr)) < 0) {
							            perror("bind");
								            close(sockfd);
									            return 1;
										        }

						        printf("=================================\n");
							    printf("智慧宿舍 UDP 服务器启动成功！\n");
							        printf("监听端口：%d\n", UDP_PORT);
								    printf("等待设备上报状态...\n");
								        printf("=================================\n");

									    /* 4. 接收设备状态 */
									    while (1) {
										            client_len = sizeof(client_addr);
											            memset(buffer, 0, sizeof(buffer));

												            int n = recvfrom(sockfd, buffer, sizeof(buffer) - 1, 0,
															                             (struct sockaddr *)&client_addr,
																		                              &client_len);

													            if (n < 0) {
															                perror("recvfrom");
																	            continue;
																		            }

														            buffer[n] = '\0';

															            printf("\n收到设备状态上报：\n");
																            printf("设备地址：%s\n", inet_ntoa(client_addr.sin_addr));
																	            printf("设备数据：%s\n", buffer);
																		        }

									        close(sockfd);
										    return 0;
}

