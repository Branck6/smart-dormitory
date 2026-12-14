
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 8888
#define BUFFER_SIZE 1024

int main(void)
{
	    int sockfd;
	        struct sockaddr_in server_addr;
		    char message[] = "DORMITORY: LIGHT ON";
		        char buffer[BUFFER_SIZE];

			    /* 1. 创建 TCP Socket */
			    sockfd = socket(AF_INET, SOCK_STREAM, 0);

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

						    /* 3. 连接服务器 */
						    if (connect(sockfd, (struct sockaddr *)&server_addr,
									                    sizeof(server_addr)) < 0) {
							            perror("connect");
								            close(sockfd);
									            return 1;
										        }

						        printf("成功连接智慧宿舍服务器！\n");

							    /* 4. 发送设备控制消息 */
							    if (send(sockfd, message, strlen(message), 0) < 0) {
								            perror("send");
									            close(sockfd);
										            return 1;
											        }

							        printf("发送消息：%s\n", message);

								    /* 5. 接收服务器回复 */
								    memset(buffer, 0, sizeof(buffer));

								        int n = recv(sockfd, buffer, sizeof(buffer) - 1, 0);

									    if (n > 0) {
										            buffer[n] = '\0';
											            printf("服务器回复：%s\n", buffer);
												        } else if (n < 0) {
														        perror("recv");
															    }

									        /* 6. 关闭连接 */
									        close(sockfd);

										    printf("客户端连接已关闭。\n");

										        return 0;
}

