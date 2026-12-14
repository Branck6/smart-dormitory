
#ifndef SMART_DORMITORY_PROTOCOL_H
#define SMART_DORMITORY_PROTOCOL_H

/* 服务器端口 */
#define TCP_SERVER_PORT 8888
#define UDP_SERVER_PORT 8889

/* 智慧宿舍控制指令 */
#define CMD_LIGHT_ON    "LIGHT_ON"
#define CMD_LIGHT_OFF   "LIGHT_OFF"
#define CMD_FAN_ON      "FAN_ON"
#define CMD_FAN_OFF     "FAN_OFF"
#define CMD_GET_STATUS  "GET_STATUS"
#define CMD_REPORT_TEMP "REPORT_TEMP"

/* 宿舍设备状态 */
typedef struct {
	    int light_status;
	        int fan_status;
		    float temperature;
		        float humidity;
} DormitoryStatus;

#endif

