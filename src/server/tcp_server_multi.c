
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define SERVER_PORT 8888
#define BUFFER_SIZE 1024

/* 每个客户端独立的数据 */
struct client_info {
	    int socket_fd;
	        struct sockaddr_in address;
};

/* 客户端线程 */
void *handle_client(void *arg)
{
	    struct client_info *info = (struct client_info *)arg;
	        int client_fd = info->socket_fd;
		    char client_ip[INET_ADDRSTRLEN];
		        char buffer[BUFFER_SIZE];

			    inet_ntop(AF_INET, &info->address.sin_addr,
					                  client_ip, sizeof(client_ip));

			        free(info);

				    printf("新客户端连接：%s\n", client_ip);

				        memset(buffer, 0, sizeof(buffer));

					    int n = recv(client_fd, buffer, sizeof(buffer) - 1, 0);

					        if (n > 0) {
							        buffer[n] = '\0';

								        printf("[%s] 收到消息：%s\n", client_ip, buffer);

									        const char *reply =
											            "智慧宿舍服务器：并发通信成功！";

										        send(client_fd, reply, strlen(reply), 0);
											    } else if (n < 0) {
												            perror("recv");
													        }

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

				    /* 1. 创建 TCP Socket */
				    server_fd = socket(AF_INET, SOCK_STREAM, 0);

				        if (server_fd < 0) {
						        perror("socket");
							        return 1;
								    }

					    /* 2. 设置端口复用 */
					    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR,
							                   &opt, sizeof(opt));

					        /* 3. 设置服务器地址 */
					        memset(&server_addr, 0, sizeof(server_addr));

						    server_addr.sin_family = AF_INET;
						        server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
							    server_addr.sin_port = htons(SERVER_PORT);

							        /* 4. 绑定端口 */
							        if (bind(server_fd, (struct sockaddr *)&server_addr,
											             sizeof(server_addr)) < 0) {
									        perror("bind");
										        close(server_fd);
											        return 1;
												    }

								    /* 5. 开始监听 */
								    if (listen(server_fd, 10) < 0) {
									            perror("listen");
										            close(server_fd);
											            return 1;
												        }

								        printf("=================================\n");
									    printf("智慧宿舍多线程 TCP 服务器启动成功！\n");
									        printf("监听端口：%d\n", SERVER_PORT);
										    printf("并发模式：pthread 多线程\n");
										        printf("等待客户端连接...\n");
											    printf("=================================\n");

											        /* 6. 循环接收客户端 */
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

																        /* 7. 为每个客户端分配独立线程参数 */
																        struct client_info *info =
																		            malloc(sizeof(struct client_info));

																	        if (info == NULL) {
																			            perror("malloc");
																				                close(client_fd);
																						            continue;
																							            }

																		        info->socket_fd = client_fd;
																			        info->address = client_addr;

																				        /* 8. 创建客户端线程 */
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

																						        /* 9. 分离线程，结束后自动释放资源 */
																						        pthread_detach(thread_id);
																							    }

												    close(server_fd);
												        return 0;
}

