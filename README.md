# 多线程命令行聊天室 (Multi-Threaded Chat Room in C++)

这是一个使用 C++ 实现的简单聊天系统，包括服务器和客户端。支持多个用户同时聊天，消息实时广播。

## 功能
- 服务器：监听端口（默认 8080），接受多个客户端连接，每个客户端一个线程处理。
- 客户端：连接服务器，输入用户名后发送/接收消息。输入 "exit" 退出。
- 实际应用：局域网聊天工具，可扩展为网络应用。

## 为什么这个项目？
- 学习网络编程、多线程和错误处理。
- 适合简历/面试：展示并发编程技能。
- 实际作用：可用于团队协作或学习socket。

## 要求
- POSIX 系统（Linux/macOS）。
- g++ 编译器。

## 构建
编译服务器：
```bash
g++ -std=c++11 -pthread server.cpp -o server
编译客户端：
g++ -std=c++11 -pthread client.cpp -o client
运行
1. 启动服务器：
./server
2. 启动多个客户端（不同终端）：
./client

	•  输入服务器 IP（默认 localhost）和端口（8080）。
	•  输入用户名。
	•  发送消息，按回车广播。

扩展想法
•  添加加密（使用 OpenSSL）。
•  支持文件传输。
•  GUI 版本（使用 Qt）。
作者：[Yi-ai-creator] | GitHub: [https://github.com/YI-ai-creator/chat-room]

