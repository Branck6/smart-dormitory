
#include <stdio.h>
#include <sqlite3.h>
#include "db.h"

static sqlite3 *db = NULL;

int db_init(void)
{
	    int rc = sqlite3_open("database/dormitory.db", &db);

	        if (rc != SQLITE_OK) {
			        printf("数据库打开失败：%s\n", sqlite3_errmsg(db));
				        return -1;
					    }

		    printf("数据库连接成功！\n");
		        return 0;
}

int db_save_environment(int room, float temp, float humidity)
{
	    const char *sql =
		            "INSERT INTO environment "
			            "(room, temperature, humidity) VALUES (?, ?, ?);";

	        sqlite3_stmt *stmt = NULL;

		    if (db == NULL)
			            return -1;

		        int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

			    if (rc != SQLITE_OK)
				            return -1;

			        sqlite3_bind_int(stmt, 1, room);
				    sqlite3_bind_double(stmt, 2, temp);
				        sqlite3_bind_double(stmt, 3, humidity);

					    rc = sqlite3_step(stmt);

					        sqlite3_finalize(stmt);

						    if (rc != SQLITE_DONE) {
							            printf("环境数据保存失败！\n");
								            return -1;
									        }

						        printf("环境数据已保存到数据库！\n");
							    return 0;
}

void db_close(void)
{
	    if (db != NULL) {
		            sqlite3_close(db);
			            db = NULL;
				        }
}
