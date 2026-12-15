#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#include "../database/db.h"

#define UDP_PORT 8889
#define TCP_PORT 8888
#define BUFFER_SIZE 1024

/* 将环境数据转发给 TCP 服务器 */
int forward_to_tcp(float temp, float humidity)
{
	    int sockfd;
	        struct sockaddr_in server_addr;
		    char message[BUFFER_SIZE];
		        char reply[BUFFER_SIZE];

			    sockfd = socket(AF_INET, SOCK_STREAM, 0);

			        if (sockfd < 0) {
					        perror("TCP socket");
						        return -1;
							    }

				    memset(&server_addr, 0, sizeof(server_addr));

				        server_addr.sin_family = AF_INET;
					    server_addr.sin_port = htons(TCP_PORT);
					        server_addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

						    if (connect(sockfd, (struct sockaddr *)&server_addr,
									                    sizeof(server_addr)) < 0) {
							            perror("连接 TCP 服务器失败");
								            close(sockfd);
									            return -1;
										        }

						        snprintf(message, sizeof(message),
									             "UPDATE_ENV,%.1f,%.1f", temp, humidity);

							    if (send(sockfd, message, strlen(message), 0) < 0) {
								            perror("发送环境数据失败");
									            close(sockfd);
										            return -1;
											        }

							        memset(reply, 0, sizeof(reply));

								    int n = recv(sockfd, reply, sizeof(reply) - 1, 0);

								        if (n > 0) {
										        reply[n] = '\0';
											        printf("TCP服务器回复：%s\n", reply);
												    } else {
													            printf("未收到 TCP 服务器回复\n");
														        }

									    close(sockfd);
									        return 0;
}

int main(void)
{
	    int sockfd;
	        struct sockaddr_in server_addr;
		    struct sockaddr_in client_addr;
		        socklen_t client_len;

			    char buffer[BUFFER_SIZE];

			        /* 初始化数据库 */
			        if (db_init() != 0) {
					        printf("数据库初始化失败！\n");
						        return 1;
							    }

				    /* 创建 UDP Socket */
				    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

				        if (sockfd < 0) {
						        perror("UDP socket");
							        db_close();
								        return 1;
									    }

					    memset(&server_addr, 0, sizeof(server_addr));

					        server_addr.sin_family = AF_INET;
						    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
						        server_addr.sin_port = htons(UDP_PORT);

							    /* 绑定 UDP 端口 */
							    if (bind(sockfd, (struct sockaddr *)&server_addr,
										                 sizeof(server_addr)) < 0) {
								            perror("UDP bind");
									            close(sockfd);
										            db_close();
											            return 1;
												        }

							        printf("=================================\n");
								    printf("智慧宿舍 UDP 服务器启动成功！\n");
								        printf("监听端口：%d\n", UDP_PORT);
									    printf("数据库存储功能：已启用\n");
									        printf("TCP 转发功能：已启用\n");
										    printf("等待设备上报数据...\n");
										        printf("=================================\n");

											    while (1) {

												            client_len = sizeof(client_addr);
													            memset(buffer, 0, sizeof(buffer));

														            int n = recvfrom(
																	                sockfd,
																			            buffer,
																				                sizeof(buffer) - 1,
																						            0,
																							                (struct sockaddr *)&client_addr,
																									            &client_len
																										            );

															            if (n < 0) {
																	                perror("recvfrom");
																			            continue;
																				            }

																            buffer[n] = '\0';

																	            printf("\n收到设备上报：\n");

																		            printf("设备地址：%s\n",
																					                   inet_ntoa(client_addr.sin_addr));

																			            printf("设备数据：%s\n", buffer);

																				            int room;
																					            float temp;
																						            float humidity;
																							            char extra;

																								            /* 解析设备数据 */
																								            if (sscanf(buffer,
																												                       "ROOM=%d,TEMP=%f,HUMIDITY=%f%c",
																														                          &room, &temp, &humidity, &extra) != 3) {

																										                printf("数据格式错误，忽略本次上报。\n");
																												            continue;
																													            }

																									            /* 检查数据范围 */
																									            if (room <= 0 ||
																												                temp < -40 || temp > 80 ||
																														            humidity < 0 || humidity > 100) {

																											                printf("环境数据超出有效范围，忽略本次上报。\n");
																													            continue;
																														            }

																										            printf("宿舍编号：%d\n", room);
																											            printf("温度：%.1f\n", temp);
																												            printf("湿度：%.1f\n", humidity);

																													            /* 保存到数据库 */
																													            if (db_save_environment(room, temp, humidity) != 0) {
																															                printf("环境数据保存失败！\n");
																																	        } else {
																																			            printf("环境数据已保存到数据库！\n");
																																				            }

																														            /* 转发给 TCP 服务器 */
																														            if (forward_to_tcp(temp, humidity) == 0) {
																																                printf("环境数据已转发给 TCP 服务器。\n");
																																		        } else {
																																				            printf("环境数据转发失败，请检查 TCP 服务器。\n");
																																					            }
																															        }

											        close(sockfd);
												    db_close();

												        return 0;
}

