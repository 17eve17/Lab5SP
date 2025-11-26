#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <iostream>
#include <string>
#include <thread>

#pragma comment(lib, "Ws2_32.lib")

void ПрийомПовідомлень(SOCKET сокет, sockaddr_in сервер)
{
    char buf[4096];
    sockaddr_in відправник;
    int len = sizeof(відправник);

    while (true) {
        int bytes = recvfrom(сокет, buf, 4095, 0, (sockaddr*)&відправник, &len);
        if (bytes > 0) {
            buf[bytes] = '\0';
            std::cout << "\nПовідомлення: " << buf << "\n> ";
        }
    }
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    std::string режим;
    std::cout << "Виберіть режим (server/client): ";
    std::getline(std::cin, режим);

    if (режим == "server") {
        SOCKET сервер = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_port = htons(1111);
        addr.sin_addr.s_addr = INADDR_ANY;

        bind(сервер, (sockaddr*)&addr, sizeof(addr));

        char buf[4096];
        sockaddr_in клієнт{};
        int клієнтLen = sizeof(клієнт);

        std::cout << "UDP-сервер запущено. Очікування повідомлень...\n";

        while (true) {
            int bytes = recvfrom(сервер, buf, 4095, 0, (sockaddr*)&клієнт, &клієнтLen);
            if (bytes > 0) {
                buf[bytes] = '\0';
                std::cout << "Повідомлення від клієнта: " << buf << "\n";
            }
        }

        closesocket(сервер);
    }
    else if (режим == "client") {
        std::string ip;
        std::cout << "Введіть IP сервера: ";
        std::getline(std::cin, ip);

        SOCKET клієнт = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        sockaddr_in сервер{};
        сервер.sin_family = AF_INET;
        inet_pton(AF_INET, ip.c_str(), &сервер.sin_addr);
        сервер.sin_port = htons(1111);

        std::thread t(ПрийомПовідомлень, клієнт, сервер);

        std::string повідомлення;
        while (true) {
            std::cout << "> ";
            std::getline(std::cin, повідомлення);
            if (повідомлення == "/exit") break;

            sendto(клієнт, повідомлення.c_str(), (int)повідомлення.size(), 0,
                (sockaddr*)&сервер, sizeof(сервер));
        }

        closesocket(клієнт);
        t.detach();
    }

    WSACleanup();
    return 0;
}
