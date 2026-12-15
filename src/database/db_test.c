
#include <stdio.h>
#include "db.h"

int main(void)
{
	    if (db_init() != 0) {
		            printf("数据库初始化失败！\n");
			            return 1;
				        }

	        printf("\n开始测试数据库写入...\n");

		    if (db_save_environment(101, 26.5, 65.0) == 0) {
			            printf("测试数据写入成功！\n");
				        } else {
						        printf("测试数据写入失败！\n");
							        db_close();
								        return 1;
									    }

		        db_close();

			    return 0;
}
