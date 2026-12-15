# 智慧宿舍管理系统

## 1. 项目简介

本项目基于 Linux 网络编程，采用 C 语言开发，使用 Socket 网络通信技术和 SQLite 数据库，实现智慧宿舍环境数据采集、设备状态控制及历史数据管理。

系统采用 TCP 和 UDP 两种通信协议，实现客户端与 Linux 服务器之间的数据交互，并通过 SQLite 数据库存储宿舍温湿度信息。

项目运行环境为 CentOS 7，主要使用 GCC 编译器进行程序编译。

## 2. 项目功能

### 2.1 TCP 通信功能
- TCP 客户端与服务器通信。
- 多客户端并发连接处理。
- 宿舍灯光开启与关闭指令。
- 宿舍风扇开启与关闭指令。
- 设备状态查询。
- 温湿度数据更新及状态反馈。

### 2.2 UDP 通信功能
- UDP 客户端上传宿舍环境数据。
- 服务器接收并解析温湿度数据。
- 对宿舍编号、温度和湿度进行合法性检查。
- 将环境数据保存到 SQLite 数据库。
- 将环境数据转发给 TCP 服务器。

### 2.3 SQLite 数据库功能
- 创建环境数据表。
- 保存宿舍温湿度历史记录。
- 查询全部环境历史记录。
- 根据宿舍编号查询最新环境数据。

### 2.4 统一客户端功能

统一客户端提供以下菜单：

| 编号 | 功能 |
|---|---|
| 1 | 开启宿舍灯光 |
| 2 | 关闭宿舍灯光 |
| 3 | 开启宿舍风扇 |
| 4 | 关闭宿舍风扇 |
| 5 | 查询设备状态 |
| 6 | 上传温湿度数据 |
| 7 | 查询全部环境历史记录 |
| 8 | 查询指定宿舍最新环境数据 |
| 0 | 退出客户端 |

## 3. 开发环境

- 操作系统：CentOS 7
- 编程语言：C
- 编译器：GCC
- 网络通信：TCP Socket、UDP Socket
- 数据库：SQLite 3
- 版本管理：Git
- 开发工具：Vim
- 虚拟机网络：VMware NAT（VMnet8）

## 4. 项目目录结构

```text
smart-dormitory/
├── client/
│   ├── smart_client.c
│   ├── tcp_client.c
│   └── udp_client.c
│
├── database/
│   └── dormitory.db
│
├── docs/
│   ├── 实验进度记录.md
│   └── 通信协议设计.md
│
├── src/
│   ├── common/
│   │   └── protocol.h
│   │
│   ├── database/
│   │   ├── db.c
│   │   ├── db.h
│   │   ├── db_init.c
│   │   ├── db_test.c
│   │   ├── db_query.c
│   │   └── db_query_latest.c
│   │
│   └── server/
│       ├── tcp_server.c
│       ├── tcp_server_multi.c
│       └── udp_server.c
│
├── .gitignore
└── README.md
```

## 5. 系统通信架构

系统主要由统一客户端、UDP 服务器、TCP 服务器和 SQLite 数据库组成。

### 5.1 TCP 通信流程

1. 客户端连接 TCP 服务器。
2. 客户端发送设备控制指令。
3. TCP 服务器接收并解析指令。
4. 服务器更新设备模拟状态。
5. 服务器将执行结果返回客户端。

TCP 通信端口：8888。

### 5.2 UDP 通信流程

1. 客户端输入宿舍编号、温度和湿度。
2. 客户端通过 UDP 发送环境数据。
3. UDP 服务器接收并解析数据。
4. 服务器检查数据合法性。
5. 服务器将数据保存到 SQLite 数据库。
6. UDP 服务器通过 TCP 连接将环境数据转发给 TCP 服务器。

UDP 通信端口：8889。

### 5.3 环境数据格式

UDP 上传格式：

```text
ROOM=101,TEMP=29.8,HUMIDITY=75.0
```

UDP 服务器转发给 TCP 服务器的格式：

```text
UPDATE_ENV,29.8,75.0
```

## 6. 数据库设计

数据库文件：

```text
database/dormitory.db
```

数据表名称：

```text
environment
```

字段设计：

| 字段名称 | 类型 | 说明 |
|---|---|---|
| id | INTEGER | 主键，自增编号 |
| room | INTEGER | 宿舍编号 |
| temperature | REAL | 温度 |
| humidity | REAL | 湿度 |
| created_at | DATETIME | 数据记录时间 |

主要 SQL 操作：

查询全部历史记录：

```sql
SELECT id, room, temperature, humidity, created_at
FROM environment
ORDER BY id DESC;
```

查询指定宿舍最新记录：

```sql
SELECT room, temperature, humidity, created_at
FROM environment
WHERE room = ?
ORDER BY id DESC
LIMIT 1;
```

## 7. 程序编译

进入项目根目录：

```bash
cd /root/projects/smart-dormitory
```

### 7.1 编译 TCP 服务器

```bash
gcc -Wall -o src/server/tcp_server_multi src/server/tcp_server_multi.c -pthread
```

### 7.2 编译 UDP 服务器

```bash
gcc -Wall -o src/server/udp_server src/server/udp_server.c src/database/db.c -lsqlite3
```

### 7.3 编译统一客户端

```bash
gcc -Wall -o client/smart_client client/smart_client.c -lsqlite3
```

### 7.4 编译数据库查询程序

```bash
gcc -Wall -o src/database/db_query src/database/db_query.c -lsqlite3
```

```bash
gcc -Wall -o src/database/db_query_latest src/database/db_query_latest.c -lsqlite3
```

## 8. 系统运行步骤

注意：以下程序需要在项目根目录运行，以保证数据库相对路径正确。

### 第一步：启动 TCP 服务器

打开第一个终端：

```bash
cd /root/projects/smart-dormitory
./src/server/tcp_server_multi
```

### 第二步：启动 UDP 服务器

打开第二个终端：

```bash
cd /root/projects/smart-dormitory
./src/server/udp_server
```

### 第三步：启动统一客户端

打开第三个终端：

```bash
cd /root/projects/smart-dormitory
./client/smart_client
```

根据菜单输入数字，即可执行相应功能。

## 9. 功能测试情况

目前已完成以下功能测试：

- [x] TCP 客户端与服务器通信
- [x] TCP 多客户端并发处理
- [x] 灯光开启与关闭指令测试
- [x] 风扇开启与关闭指令测试
- [x] 设备状态查询测试
- [x] UDP 环境数据上传测试
- [x] UDP 数据解析测试
- [x] UDP 数据转发至 TCP 服务器测试
- [x] SQLite 数据库初始化测试
- [x] 温湿度数据保存测试
- [x] 全部环境历史记录查询测试
- [x] 指定宿舍最新数据查询测试
- [x] 统一客户端八项菜单功能测试
- [x] Git 项目版本提交
- [x] 项目压缩备份

数据库测试中已成功保存并查询宿舍 101 的 5 条环境记录。

## 10. 当前项目说明与后续扩展

当前设备控制功能通过 TCP 服务器内存状态模拟实现，尚未连接真实灯光和风扇控制硬件。

当前已完成 Linux 网络通信、数据解析、数据库存储及查询等软件功能。

后续可以继续扩展：

1. 接入 ESP8266 Wi-Fi 模块。
2. 实现真实温湿度传感器数据采集。
3. 接入继电器，实现灯光和风扇的实际控制。
4. 增加 Web 或手机端远程管理界面。
5. 增加用户登录和权限管理。

## 11. 项目备份

项目压缩备份文件：

```text
/root/projects/smart-dormitory-backup.tar.gz
```

Git 当前分支：

```text
master
```

项目已完成版本提交，并建立 Git 版本管理记录。

---

**项目名称：智慧宿舍管理系统**

**开发语言：C**

**运行平台：CentOS 7**

**主要技术：TCP、UDP、Socket、SQLite、Git**
