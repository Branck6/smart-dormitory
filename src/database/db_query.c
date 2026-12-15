
#include <stdio.h>
#include <sqlite3.h>

int main(void)
{
	    sqlite3 *db = NULL;
	        sqlite3_stmt *stmt = NULL;

		    const char *sql =
			            "SELECT id, room, temperature, humidity, created_at "
				            "FROM environment ORDER BY id DESC;";

		        int rc = sqlite3_open("database/dormitory.db", &db);

			    if (rc != SQLITE_OK) {
				            printf("数据库打开失败：%s\n", sqlite3_errmsg(db));
					            sqlite3_close(db);
						            return 1;
							        }

			        printf("数据库连接成功！\n");
				    printf("============================================\n");
				        printf("智慧宿舍环境历史数据查询\n");
					    printf("============================================\n");

					        rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

						    if (rc != SQLITE_OK) {
							            printf("查询准备失败：%s\n", sqlite3_errmsg(db));
								            sqlite3_close(db);
									            return 1;
										        }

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

								        if (rc != SQLITE_DONE) {
										        printf("查询执行失败：%s\n", sqlite3_errmsg(db));
											    } else {
												            printf("------------------------------------------------------------\n");
													            printf("共查询到 %d 条环境记录。\n", count);
														        }

									    sqlite3_finalize(stmt);
									        sqlite3_close(db);

										    return 0;
}
