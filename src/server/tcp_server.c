
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define SERVER_PORT 8888
#define BUFFER_SIZE 1024

int main(void)
{
    int server_fd, client_fd;
    int opt = 1;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;
    char buffer[BUFFER_SIZE];

    /* 1. 创建 TCP Socket */
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        return 1;
    }

    /* 2. 允许端口快速重用 */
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
    if (listen(server_fd, 5) < 0) {
        perror("listen");
        close(server_fd);
        return 1;
    }

    printf("=================================\n");
    printf("智慧宿舍 TCP 服务器启动成功！\n");
    printf("监听端口：%d\n", SERVER_PORT);
    printf("等待客户端连接...\n");
    printf("=================================\n");

    /* 6. 循环等待客户端 */
    while (1) {
        client_len = sizeof(client_addr);

        client_fd = accept(server_fd,
                           (struct sockaddr *)&client_addr,
                           &client_len);

        if (client_fd < 0) {
            perror("accept");
            continue;
        }

        printf("客户端已连接：%s\n",
               inet_ntoa(client_addr.sin_addr));

        memset(buffer, 0, sizeof(buffer));

        /* 7. 接收客户端消息 */
        int n = recv(client_fd, buffer,
                     sizeof(buffer) - 1, 0);

        if (n > 0) {
            buffer[n] = '\0';
            printf("收到消息：%s\n", buffer);

            /* 8. 回复客户端 */
            const char *reply =
                "智慧宿舍服务器：消息接收成功！";

            send(client_fd, reply, strlen(reply), 0);
        }

        close(client_fd);
        printf("客户端连接已关闭。\n");
    }

    close(server_fd);
    return 0;
}

