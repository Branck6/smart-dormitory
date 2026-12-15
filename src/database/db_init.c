
#include <stdio.h>
#include <sqlite3.h>

int main(void)
{
	    sqlite3 *db;
	        char *err_msg = NULL;

		    int rc = sqlite3_open("database/dormitory.db", &db);

		        if (rc != SQLITE_OK) {
				        printf("数据库打开失败：%s\n", sqlite3_errmsg(db));
					        sqlite3_close(db);
						        return 1;
							    }

			    const char *sql =
				            "CREATE TABLE IF NOT EXISTS environment ("
					            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
						            "room INTEGER NOT NULL,"
							            "temperature REAL NOT NULL,"
								            "humidity REAL NOT NULL,"
									            "created_at DATETIME DEFAULT CURRENT_TIMESTAMP"
										            ");";

			        rc = sqlite3_exec(db, sql, NULL, NULL, &err_msg);

				    if (rc != SQLITE_OK) {
					            printf("数据表创建失败：%s\n", err_msg);
						            sqlite3_free(err_msg);
							            sqlite3_close(db);
								            return 1;
									        }

				        printf("智慧宿舍数据库初始化成功！\n");
					    printf("环境数据表 environment 创建成功！\n");

					        sqlite3_close(db);

						    return 0;
}
