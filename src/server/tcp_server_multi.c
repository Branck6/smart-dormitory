
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#include "../common/protocol.h"

#define BUFFER_SIZE 1024

/* 宿舍设备及环境状态 */
DormitoryStatus dorm_status = {0, 0, 26.5f, 60.0f};

/* 互斥锁，保护共享状态 */
pthread_mutex_t status_mutex = PTHREAD_MUTEX_INITIALIZER;

/* 客户端信息 */
struct client_info {
	    int socket_fd;
	        struct sockaddr_in address;
};

/* 处理客户端请求 */
void *handle_client(void *arg)
{
	    struct client_info *info = (struct client_info *)arg;
	        int client_fd = info->socket_fd;

		    char client_ip[INET_ADDRSTRLEN];
		        char buffer[BUFFER_SIZE];
			    char reply[BUFFER_SIZE];

			        inet_ntop(AF_INET, &info->address.sin_addr,
						              client_ip, sizeof(client_ip));

				    free(info);

				        memset(buffer, 0, sizeof(buffer));
					    memset(reply, 0, sizeof(reply));

					        printf("新客户端连接：%s\n", client_ip);

						    int n = recv(client_fd, buffer, sizeof(buffer) - 1, 0);

						        if (n <= 0) {
								        if (n < 0) {
										            perror("recv");
											            }
									        close(client_fd);
										        return NULL;
											    }

							    buffer[n] = '\0';

							        /* 去除换行符 */
							        buffer[strcspn(buffer, "\r\n")] = '\0';

								    printf("[%s] 收到指令：%s\n", client_ip, buffer);

								        pthread_mutex_lock(&status_mutex);

									    if (strcmp(buffer, CMD_LIGHT_ON) == 0) {

										            dorm_status.light_status = 1;
											            snprintf(reply, sizeof(reply), "执行成功：宿舍灯已开启");

												        } else if (strcmp(buffer, CMD_LIGHT_OFF) == 0) {

														        dorm_status.light_status = 0;
															        snprintf(reply, sizeof(reply), "执行成功：宿舍灯已关闭");

																    } else if (strcmp(buffer, CMD_FAN_ON) == 0) {

																	            dorm_status.fan_status = 1;
																		            snprintf(reply, sizeof(reply), "执行成功：宿舍风扇已开启");

																			        } else if (strcmp(buffer, CMD_FAN_OFF) == 0) {

																					        dorm_status.fan_status = 0;
																						        snprintf(reply, sizeof(reply), "执行成功：宿舍风扇已关闭");

																							    } else if (strncmp(buffer, "UPDATE_ENV,", 11) == 0) {

																								            float temp;
																									            float humidity;

																										            if (sscanf(buffer + 11, "%f,%f", &temp, &humidity) == 2) {

																												                if (temp >= -40 && temp <= 80 &&
																																                humidity >= 0 && humidity <= 100) {

																															                dorm_status.temperature = temp;
																																	                dorm_status.humidity = humidity;

																																			                snprintf(reply, sizeof(reply),
																																							                         "环境数据更新成功：温度=%.1f，湿度=%.1f",
																																										                          temp, humidity);

																																					            } else {
																																							                    snprintf(reply, sizeof(reply),
																																											                             "错误：温湿度数据超出范围");
																																									                }

																														        } else {
																																            snprintf(reply, sizeof(reply),
																																			                         "错误：温湿度数据格式不正确");
																																	            }

																											        } else if (strcmp(buffer, CMD_GET_STATUS) == 0) {

																													        snprintf(reply, sizeof(reply),
																																                 "设备状态：灯=%s，风扇=%s，温度=%.1f，湿度=%.1f",
																																		                  dorm_status.light_status ? "开启" : "关闭",
																																				                   dorm_status.fan_status ? "开启" : "关闭",
																																						                    dorm_status.temperature,
																																								                     dorm_status.humidity);

																														    } else {

																															            snprintf(reply, sizeof(reply),
																																		                     "错误：无法识别的控制指令");
																																        }

									        pthread_mutex_unlock(&status_mutex);

										    send(client_fd, reply, strlen(reply), 0);

										        printf("[%s] 回复客户端：%s\n", client_ip, reply);

											    close(client_fd);

											        printf("客户端 %s 已断开连接。\n", client_ip);

												    return NULL;
}

int main(void)
{
	    int server_fd;
	        int opt = 1;

		    struct sockaddr_in server_addr;
		        struct sockaddr_in client_addr;

			    socklen_t client_len;
			        pthread_t thread_id;

				    /* 创建 TCP Socket */
				    server_fd = socket(AF_INET, SOCK_STREAM, 0);

				        if (server_fd < 0) {
						        perror("socket");
							        return 1;
								    }

					    /* 设置端口复用 */
					    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR,
							                   &opt, sizeof(opt));

					        memset(&server_addr, 0, sizeof(server_addr));

						    server_addr.sin_family = AF_INET;
						        server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
							    server_addr.sin_port = htons(TCP_SERVER_PORT);

							        /* 绑定端口 */
							        if (bind(server_fd, (struct sockaddr *)&server_addr,
											             sizeof(server_addr)) < 0) {
									        perror("bind");
										        close(server_fd);
											        return 1;
												    }

								    /* 开始监听 */
								    if (listen(server_fd, 10) < 0) {
									            perror("listen");
										            close(server_fd);
											            return 1;
												        }

								        printf("=================================\n");
									    printf("智慧宿舍多线程 TCP 服务器启动成功！\n");
									        printf("监听端口：%d\n", TCP_SERVER_PORT);
										    printf("并发模式：pthread 多线程\n");
										        printf("设备控制：已启用\n");
											    printf("温湿度更新：已启用\n");
											        printf("等待客户端连接...\n");
												    printf("=================================\n");

												        while (1) {

														        client_len = sizeof(client_addr);

															        int client_fd = accept(
																		            server_fd,
																			                (struct sockaddr *)&client_addr,
																					            &client_len
																						            );

																        if (client_fd < 0) {
																		            perror("accept");
																			                continue;
																					        }

																	        struct client_info *info =
																			            malloc(sizeof(struct client_info));

																		        if (info == NULL) {
																				            perror("malloc");
																					                close(client_fd);
																							            continue;
																								            }

																			        info->socket_fd = client_fd;
																				        info->address = client_addr;

																					        int result = pthread_create(
																								            &thread_id,
																									                NULL,
																											            handle_client,
																												                info
																														        );

																						        if (result != 0) {
																								            fprintf(stderr, "pthread_create 失败：%s\n",
																											                        strerror(result));
																									                close(client_fd);
																											            free(info);
																												                continue;
																														        }

																							        pthread_detach(thread_id);
																								    }

													    close(server_fd);
													        pthread_mutex_destroy(&status_mutex);

														    return 0;
}

