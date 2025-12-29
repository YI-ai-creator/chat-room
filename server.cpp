```cpp
#include <iostream>
#include <vector>
#include <string>
#include <pthread.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <cstring>
#include <mutex>

#define PORT 8080
#define BUFFER_SIZE 1024

std::vector<int> clients;  // 存储客户端 socket
std::mutex clients_mutex;  // 线程安全锁

// 广播消息给所有客户端
void broadcast(const std::string& message, int sender_fd) {
    std::lock_guard<std::mutex> lock(clients_mutex);
    for (int client_fd : clients) {
        if (client_fd != sender_fd) {
            send(client_fd, message.c_str(), message.size(), 0);
        }
    }
}

// 每个客户端的处理线程
void* handle_client(void* arg) {
    int client_fd = *(int*)arg;
    char buffer[BUFFER_SIZE] = {0};
    std::string username;

    // 接收用户名
    int valread = read(client_fd, buffer, BUFFER_SIZE);
    if (valread > 0) {
        username = std::string(buffer, valread);
        std::string welcome = username + " 已加入聊天室！\n";
        std::cout << welcome;
        broadcast(welcome, client_fd);
    }

    // 循环接收消息
    while (true) {
        memset(buffer, 0, BUFFER_SIZE);
        valread = read(client_fd, buffer, BUFFER_SIZE);
        if (valread <= 0) {
            // 客户端断开
            std::string leave = username + " 已离开聊天室。\n";
            std::cout << leave;
            broadcast(leave, client_fd);

            // 移除客户端
            std::lock_guard<std::mutex> lock(clients_mutex);
            auto it = std::find(clients.begin(), clients.end(), client_fd);
            if (it != clients.end()) clients.erase(it);
            close(client_fd);
            break;
        }

        std::string message = username + ": " + std::string(buffer, valread);
        std::cout << message;
        broadcast(message, client_fd);
    }

    pthread_exit(NULL);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // 创建 socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // 设置选项
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // 绑定
    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // 监听
    if (listen(server_fd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    std::cout << "服务器启动，监听端口 " << PORT << std::endl;

    while (true) {
        if ((new_socket = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen)) < 0) {
            perror("accept");
            continue;
        }

        // 添加新客户端
        {
            std::lock_guard<std::mutex> lock(clients_mutex);
            clients.push_back(new_socket);
        }

        // 创建线程处理客户端
        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, handle_client, (void*)&new_socket) < 0) {
            perror("could not create thread");
        }
        pthread_detach(thread_id);  // 自动回收线程
    }

    close(server_fd);
    return 0;
}