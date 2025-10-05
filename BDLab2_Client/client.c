#define _WINSOCK_DEPRECATED_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <windows.h>
#pragma comment(lib, "ws2_32.lib")

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    WSADATA wsaData;
    SOCKET clientSocket;
    struct sockaddr_in serverAddr;
    char buffer[1024];

    // Инициализация Winsock
    WSAStartup(MAKEWORD(2, 2), &wsaData);

    // Создание сокета клиента
    clientSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8888);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1"); // или IP сервера

    // Подключение к серверу
    if (connect(clientSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        printf("Ошибка подключения к серверу.\n");
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    while (1) {
        // Отправка сообщения серверу
        printf("Введите сообщение (или 'exit' для выхода): ");
        fgets(buffer, sizeof(buffer), stdin);

        // Удаление символа новой строки из конца строки
        buffer[strcspn(buffer, "\n")] = 0;

        // Проверка на выход
        if (strcmp(buffer, "exit") == 0) {
            break; // Выход из цикла
        }

        send(clientSocket, buffer, strlen(buffer), 0);

        // Получение ответа от сервера
        int recvSize = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
        if (recvSize > 0) {
            buffer[recvSize] = '\0'; // Завершение строки
            printf("Ответ от сервера: %s\n", buffer);
        }
        else {
            printf("Ошибка получения ответа от сервера.\n");
            break; // Выход из цикла в случае ошибки
        }
    }

    // Закрытие сокета и очистка Winsock
    closesocket(clientSocket);
    WSACleanup();

    return 0;
}