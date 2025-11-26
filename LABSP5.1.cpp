#include <winsock2.h>
#include <iostream>
#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsaData;
    WORD DLLVersion = MAKEWORD(2, 2);

    // Ініціалізація бібліотеки сокетів
    if (WSAStartup(DLLVersion, &wsaData) != 0) {
        std::cout << "Помилка WSAStartup\n";
        return 1;
    }

    // Створення серверного сокета
    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == INVALID_SOCKET) {
        std::cout << "Помилка створення сокета\n";
        return 1;
    }

    // Налаштування адреси сервера
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(1111);        // порт, на якому працює сервер
    addr.sin_addr.s_addr = INADDR_ANY;  // приймати підключення з будь-якої IP-адреси

    // Прив’язування сокета до порту
    if (bind(serverSocket, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
        std::cout << "Помилка bind\n";
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    // Перехід у режим очікування підключень
    listen(serverSocket, SOMAXCONN);
    std::cout << "Сервер запущено, очікую клієнта...\n";

    // Прийом одного клієнта
    SOCKET clientSocket = accept(serverSocket, nullptr, nullptr);
    if (clientSocket == INVALID_SOCKET) {
        std::cout << "Помилка accept\n";
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }
    std::cout << "Клієнт підключився!\n";

    char buffer[256];
    while (true) {
        int bytes = recv(clientSocket, buffer, sizeof(buffer), 0);
        if (bytes <= 0) break;

        buffer[bytes] = '\0';
        std::cout << "Повідомлення від клієнта: " << buffer << std::endl;

        send(clientSocket, buffer, bytes, 0);
    }

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();
    return 0;
}
