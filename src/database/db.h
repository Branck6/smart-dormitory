#ifndef DB_H
#define DB_H

int db_init(void);

int db_save_environment(int room, float temp, float humidity);

void db_close(void);

#endif
