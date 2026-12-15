
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sqlite3.h>

#define SERVER_IP "192.168.235.128"
#define TCP_PORT 8888
#define UDP_PORT 8889
#define BUFFER_SIZE 2048
#define DB_PATH "database/dormitory.db"

/* TCP设备控制与状态查询 */
void tcp_send_command(const char *command)
{
	    int sockfd;
	        struct sockaddr_in server_addr;
		    char buffer[BUFFER_SIZE];

		        sockfd = socket(AF_INET, SOCK_STREAM, 0);
			    if (sockfd < 0) {
				            perror("创建Socket失败");
					            return;
						        }

			        memset(&server_addr, 0, sizeof(server_addr));
				    server_addr.sin_family = AF_INET;
				        server_addr.sin_port = htons(TCP_PORT);

					    if (inet_pton(AF_INET, SERVER_IP,
								                      &server_addr.sin_addr) <= 0) {
						            printf("服务器IP地址错误！\n");
							            close(sockfd);
								            return;
									        }

					        if (connect(sockfd, (struct sockaddr *)&server_addr,
									                sizeof(server_addr)) < 0) {
							        perror("连接TCP服务器失败");
								        close(sockfd);
									        return;
										    }

						    if (send(sockfd, command, strlen(command), 0) < 0) {
							            perror("发送指令失败");
								            close(sockfd);
									            return;
										        }

						        memset(buffer, 0, sizeof(buffer));
							    int n = recv(sockfd, buffer, sizeof(buffer) - 1, 0);

							        if (n > 0) {
									        buffer[n] = '\0';
										        printf("\n服务器回复：%s\n", buffer);
											    } else {
												            printf("未收到服务器回复！\n");
													        }

								    close(sockfd);
}

/* UDP上传温湿度 */
void udp_report_environment(void)
{
	    int sockfd;
	        struct sockaddr_in server_addr;
		    char message[BUFFER_SIZE];
		        int room;
			    float temperature, humidity;

			        printf("请输入宿舍编号：");
				    if (scanf("%d", &room) != 1 || room <= 0) {
					            printf("宿舍编号无效！\n");
						            return;
							        }

				        printf("请输入温度（-40~80）：");
					    if (scanf("%f", &temperature) != 1 ||
							            temperature < -40 || temperature > 80) {
						            printf("温度无效！\n");
							            return;
								        }

					        printf("请输入湿度（0~100）：");
						    if (scanf("%f", &humidity) != 1 ||
								            humidity < 0 || humidity > 100) {
							            printf("湿度无效！\n");
								            return;
									        }

						        snprintf(message, sizeof(message),
									             "ROOM=%d,TEMP=%.1f,HUMIDITY=%.1f",
										                  room, temperature, humidity);

							    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
							        if (sockfd < 0) {
									        perror("创建UDP Socket失败");
										        return;
											    }

								    memset(&server_addr, 0, sizeof(server_addr));
								        server_addr.sin_family = AF_INET;
									    server_addr.sin_port = htons(UDP_PORT);

									        if (inet_pton(AF_INET, SERVER_IP,
													                  &server_addr.sin_addr) <= 0) {
											        printf("服务器IP地址错误！\n");
												        close(sockfd);
													        return;
														    }

										    if (sendto(sockfd, message, strlen(message), 0,
													                   (struct sockaddr *)&server_addr,
															                  sizeof(server_addr)) < 0) {
											            perror("发送环境数据失败");
												        } else {
														        printf("\n环境数据已发送：%s\n", message);
															    }

										        close(sockfd);
}

/* 查询全部环境历史记录 */
void query_all_environment(void)
{
	    sqlite3 *db = NULL;
	        sqlite3_stmt *stmt = NULL;

		    const char *sql =
			            "SELECT id, room, temperature, humidity, created_at "
				            "FROM environment ORDER BY id DESC;";

		        int rc = sqlite3_open(DB_PATH, &db);

			    if (rc != SQLITE_OK) {
				            printf("数据库打开失败：%s\n", sqlite3_errmsg(db));
					            sqlite3_close(db);
						            return;
							        }

			        rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

				    if (rc != SQLITE_OK) {
					            printf("查询准备失败：%s\n", sqlite3_errmsg(db));
						            sqlite3_close(db);
							            return;
								        }

				        printf("\n========== 环境历史记录 ==========\n");
					    printf("%-6s %-8s %-12s %-12s %-20s\n",
							               "编号", "宿舍", "温度(℃)", "湿度(%)", "记录时间");
					        printf("------------------------------------------------------------\n");

						    int count = 0;

						        while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
								        printf("%-6d %-8d %-12.1f %-12.1f %-20s\n",
											               sqlite3_column_int(stmt, 0),
												                      sqlite3_column_int(stmt, 1),
														                     sqlite3_column_double(stmt, 2),
																                    sqlite3_column_double(stmt, 3),
																		                   (const char *)sqlite3_column_text(stmt, 4));
									        count++;
										    }

							    if (rc == SQLITE_DONE) {
								            printf("--------------------------------------------\n");
									            printf("共查询到 %d 条环境记录。\n", count);
										        } else {
												        printf("查询执行失败：%s\n", sqlite3_errmsg(db));
													    }

							        sqlite3_finalize(stmt);
								    sqlite3_close(db);
}

/* 查询指定宿舍最新环境数据 */
void query_latest_environment(void)
{
	    sqlite3 *db = NULL;
	        sqlite3_stmt *stmt = NULL;
		    int room;

		        printf("请输入要查询的宿舍编号：");

			    if (scanf("%d", &room) != 1 || room <= 0) {
				            printf("宿舍编号无效！\n");
					            return;
						        }

			        const char *sql =
					        "SELECT room, temperature, humidity, created_at "
						        "FROM environment WHERE room = ? "
							        "ORDER BY id DESC LIMIT 1;";

				    int rc = sqlite3_open(DB_PATH, &db);

				        if (rc != SQLITE_OK) {
						        printf("数据库打开失败：%s\n", sqlite3_errmsg(db));
							        sqlite3_close(db);
								        return;
									    }

					    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

					        if (rc != SQLITE_OK) {
							        printf("查询准备失败：%s\n", sqlite3_errmsg(db));
								        sqlite3_close(db);
									        return;
										    }

						    sqlite3_bind_int(stmt, 1, room);

						        printf("\n========== 最新环境数据 ==========\n");
							    printf("宿舍编号：%d\n", room);

							        rc = sqlite3_step(stmt);

								    if (rc == SQLITE_ROW) {
									            printf("温度：%.1f ℃\n",
												                   sqlite3_column_double(stmt, 1));
										            printf("湿度：%.1f %%\n",
													                   sqlite3_column_double(stmt, 2));
											            printf("更新时间：%s\n",
														                   (const char *)sqlite3_column_text(stmt, 3));
												        } else if (rc == SQLITE_DONE) {
														        printf("没有找到该宿舍的环境记录！\n");
															    } else {
																            printf("查询失败：%s\n", sqlite3_errmsg(db));
																	        }

								        printf("==================================\n");

									    sqlite3_finalize(stmt);
									        sqlite3_close(db);
}

/* 主菜单 */
int main(void)
{
	    int choice;

	        while (1) {
			        printf("\n");
				        printf("====================================\n");
					        printf("         智慧宿舍管理客户端\n");
						        printf("====================================\n");
							        printf("1. 开启宿舍灯光\n");
								        printf("2. 关闭宿舍灯光\n");
									        printf("3. 开启宿舍风扇\n");
										        printf("4. 关闭宿舍风扇\n");
											        printf("5. 查询设备状态\n");
												        printf("6. 上传温湿度数据\n");
													        printf("7. 查询全部环境历史记录\n");
														        printf("8. 查询指定宿舍最新环境数据\n");
															        printf("0. 退出客户端\n");
																        printf("====================================\n");
																	        printf("请选择功能：");

																		        if (scanf("%d", &choice) != 1) {
																				            printf("输入无效，请重新启动客户端。\n");
																					                break;
																							        }

																			        switch (choice) {
																					            case 1:
																							                    tcp_send_command("LIGHT_ON");
																									                    break;
																											                case 2:
																											                    tcp_send_command("LIGHT_OFF");
																													                    break;
																															                case 3:
																															                    tcp_send_command("FAN_ON");
																																	                    break;
																																			                case 4:
																																			                    tcp_send_command("FAN_OFF");
																																					                    break;
																																							                case 5:
																																							                    tcp_send_command("GET_STATUS");
																																									                    break;
																																											                case 6:
																																											                    udp_report_environment();
																																													                    break;
																																															                case 7:
																																															                    query_all_environment();
																																																	                    break;
																																																			                case 8:
																																																			                    query_latest_environment();
																																																					                    break;
																																																							                case 0:
																																																							                    printf("智慧宿舍客户端已退出。\n");
																																																									                    return 0;
																																																											                default:
																																																											                    printf("无效选项，请重新选择！\n");
																																																													            }
																				    }

		    return 0;
}
