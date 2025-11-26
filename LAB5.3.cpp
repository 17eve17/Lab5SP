#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <iostream>
#include <string>

#pragma comment(lib, "Ws2_32.lib")

DWORD WINAPI КлиентПоток(LPVOID param)
{
    SOCKET клієнт = (SOCKET)param;
    const int BUF = 4096;
    char buf[BUF];

    while (true) {
        int len = recv(клієнт, buf, BUF - 1, 0);
        if (len <= 0) break;
        buf[len] = '\0';
        send(клієнт, buf, len, 0);
    }

    closesocket(клієнт);
    return 0;
}

int main()
{
    WSADATA data;
    if (WSAStartup(MAKEWORD(2, 2), &data) != 0) {
        std::cout << "Помилка запуску WSA\n";
        return 1;
    }

    std::string порт;
    std::cout << "Введіть порт сервера: ";
    std::getline(std::cin, порт);

    addrinfo hints{};
    addrinfo* res = nullptr;
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;
    hints.ai_flags = AI_PASSIVE;

    if (getaddrinfo(nullptr, порт.c_str(), &hints, &res) != 0) {
        std::cout << "Помилка getaddrinfo\n";
        WSACleanup();
        return 1;
    }

    SOCKET сервер = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (сервер == INVALID_SOCKET) {
        std::cout << "Помилка socket\n";
        freeaddrinfo(res);
        WSACleanup();
        return 1;
    }

    if (bind(сервер, res->ai_addr, (int)res->ai_addrlen) != 0) {
        std::cout << "Помилка bind\n";
        freeaddrinfo(res);
        closesocket(сервер);
        WSACleanup();
        return 1;
    }

    freeaddrinfo(res);

    if (listen(сервер, SOMAXCONN) != 0) {
        std::cout << "Помилка listen\n";
        closesocket(сервер);
        WSACleanup();
        return 1;
    }

    std::cout << "Сервер запущено. Очікування клієнтів...\n";

    while (true) {
        SOCKET клієнт = accept(сервер, nullptr, nullptr);
        if (клієнт == INVALID_SOCKET) continue;

        HANDLE потік = CreateThread(
            nullptr,
            0,
            КлиентПоток,
            (LPVOID)клієнт,
            0,
            nullptr
        );

        if (потік != nullptr) CloseHandle(потік);
    }

    closesocket(сервер);
    WSACleanup();
    return 0;
}
