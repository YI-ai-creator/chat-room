#include <iostream>
#include <string>
#include <pthread.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <cstring>

#define BUFFER_SIZE 1024

int sock = 0;

// 接收消息线程
void* receive_messages(void* arg) {
    char buffer[BUFFER_SIZE] = {0};
    while (true) {
        int valread = read(sock, buffer, BUFFER_SIZE);
        if (valread > 0) {
            std::cout << std::string(buffer, valread);
        } else {
            std::cout << "与服务器断开连接。\n";
            break;
        }
        memset(buffer, 0, BUFFER_SIZE);
    }
    pthread_exit(NULL);
}

int main() {
    struct sockaddr_in serv_addr;
    std::string server_ip = "127.0.0.1";  // 默认 localhost
    int port = 8080;

    std::cout << "输入服务器 IP (默认 127.0.0.1): ";
    std::string input;
    std::getline(std::cin, input);
    if (!input.empty()) server_ip = input;

    std::cout << "输入端口 (默认 8080): ";
    std::getline(std::cin, input);
    if (!input.empty()) port = std::stoi(input);

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        std::cout << "Socket 创建失败\n";
        return -1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);

    if (inet_pton(AF_INET, server_ip.c_str(), &serv_addr.sin_addr) <= 0) {
        std::cout << "无效地址\n";
        return -1;
    }

    if (connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        std::cout << "连接失败\n";
        return -1;
    }

    std::cout << "连接成功！输入用户名: ";
    std::string username;
    std::getline(std::cin, username);
    send(sock, username.c_str(), username.size(), 0);

    // 创建接收线程
    pthread_t receive_thread;
    if (pthread_create(&receive_thread, NULL, receive_messages, NULL) < 0) {
        std::cout << "创建接收线程失败\n";
        return -1;
    }

    // 发送消息循环
    std::string message;
    while (true) {
        std::getline(std::cin, message);
        if (message == "exit") break;
        send(sock, message.c_str(), message.size(), 0);
    }

    close(sock);
    std::cout << "已退出聊天室。\n";
    return 0;
}