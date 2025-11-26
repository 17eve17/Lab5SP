#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <string>

#pragma comment(lib, "Ws2_32.lib")

int main()
{
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "Помилка: WSAStartup не вдалася\n";
        return 1;
    }

    std::string server_ip;
    std::string port_str;
    std::cout << "Введіть IP сервера: ";
    std::getline(std::cin, server_ip);
    std::cout << "Введіть порт сервера: ";
    std::getline(std::cin, port_str);

    addrinfo hints{};
    addrinfo* result = nullptr;
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;

    if (getaddrinfo(server_ip.c_str(), port_str.c_str(), &hints, &result) != 0) {
        std::cerr << "Помилка: некоректна адреса або порт\n";
        WSACleanup();
        return 1;
    }

    SOCKET sock = INVALID_SOCKET;
    addrinfo* ptr = result;
    for (; ptr != nullptr; ptr = ptr->ai_next) {
        sock = socket(ptr->ai_family, ptr->ai_socktype, ptr->ai_protocol);
        if (sock == INVALID_SOCKET) continue;
        if (connect(sock, ptr->ai_addr, (int)ptr->ai_addrlen) == 0) break;
        closesocket(sock);
        sock = INVALID_SOCKET;
    }

    freeaddrinfo(result);

    if (sock == INVALID_SOCKET) {
        std::cerr << "Помилка: не вдалося підключитися до сервера\n";
        WSACleanup();
        return 1;
    }

    std::cout << "Підключено до сервера. Введіть повідомлення. Для виходу введіть /exit\n";

    const int BUF_SIZE = 4096;
    char recvbuf[BUF_SIZE];

    while (true) {
        std::string sendline;
        std::getline(std::cin, sendline);
        if (!std::cin) break;
        if (sendline == "/exit") break;

        int tosend = (int)sendline.size();
        int sent = 0;
        while (sent < tosend) {
            int s = send(sock, sendline.c_str() + sent, tosend - sent, 0);
            if (s == SOCKET_ERROR) {
                std::cerr << "Помилка: не вдалося відправити дані\n";
                closesocket(sock);
                WSACleanup();
                return 1;
            }
            sent += s;
        }

        int recvlen = recv(sock, recvbuf, BUF_SIZE - 1, 0);
        if (recvlen > 0) {
            recvbuf[recvlen] = '\0';
            std::cout << "Від сервера: " << recvbuf << "\n";
        }
        else if (recvlen == 0) {
            std::cout << "Сервер закрив з'єднання\n";
            break;
        }
        else {
            std::cerr << "Помилка: не вдалося отримати відповідь\n";
            break;
        }
    }

    closesocket(sock);
    WSACleanup();
    std::cout << "Клієнт завершив роботу\n";
    return 0;
}
