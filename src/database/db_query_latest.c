
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

int main(int argc, char *argv[])
{
	    sqlite3 *db = NULL;
	        sqlite3_stmt *stmt = NULL;
		    int room;
		        int rc;

			    if (argc != 2) {
				            printf("使用方法：%s 宿舍编号\n", argv[0]);
					            printf("例如：%s 101\n", argv[0]);
						            return 1;
							        }

			        room = atoi(argv[1]);

				    if (room <= 0) {
					            printf("错误：宿舍编号必须是正整数！\n");
						            return 1;
							        }

				        rc = sqlite3_open("database/dormitory.db", &db);

					    if (rc != SQLITE_OK) {
						            printf("数据库打开失败：%s\n", sqlite3_errmsg(db));
							            sqlite3_close(db);
								            return 1;
									        }

					        const char *sql =
							        "SELECT room, temperature, humidity, created_at "
								        "FROM environment "
									        "WHERE room = ? "
										        "ORDER BY id DESC LIMIT 1;";

						    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

						        if (rc != SQLITE_OK) {
								        printf("SQL 查询准备失败：%s\n", sqlite3_errmsg(db));
									        sqlite3_close(db);
										        return 1;
											    }

							    sqlite3_bind_int(stmt, 1, room);

							        printf("====================================\n");
								    printf("智慧宿舍最新环境状态查询\n");
								        printf("====================================\n");
									    printf("查询宿舍：%d\n", room);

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

										        printf("====================================\n");

											    sqlite3_finalize(stmt);
											        sqlite3_close(db);

												    return 0;
}
