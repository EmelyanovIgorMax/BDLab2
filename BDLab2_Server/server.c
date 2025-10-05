#define _WINSOCK_DEPRECATED_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <windows.h>
#pragma comment(lib, "ws2_32.lib")

typedef struct {
    SOCKET clientSocket;
    int clientId; // Идентификатор клиента
} ClientData;

DWORD WINAPI ClientHandler(void* data) {
    ClientData* clientData = (ClientData*)data;
    char buffer[1024];
    int recvSize;

    // Цикл приема данных от клиента
    while ((recvSize = recv(clientData->clientSocket, buffer, sizeof(buffer), 0)) != SOCKET_ERROR && recvSize > 0) {
        buffer[recvSize] = '\0'; // Завершение строки
        printf("Получено от клиента %d: %s\n", clientData->clientId, buffer);

        // Эхо-ответ клиенту
        send(clientData->clientSocket, buffer, recvSize, 0);
    }

    // Клиент отключился
    printf("Клиент %d отключен.\n", clientData->clientId);
    closesocket(clientData->clientSocket);
    free(clientData);
    return 0;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    WSADATA wsaData;
    SOCKET serverSocket, clientSocket;
    struct sockaddr_in serverAddr, clientAddr;
    int addrLen = sizeof(clientAddr);
    static int clientCount = 0; // Счетчик подключенных клиентов

    // Инициализация Winsock
    WSAStartup(MAKEWORD(2, 2), &wsaData);

    // Создание сокета сервера
    serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(8888);

    // Привязка сокета к адресу
    bind(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr));

    // Ожидание клиентов
    listen(serverSocket, SOMAXCONN);
    printf("Сервер запущен на порту 8888. Ожидание подключения...\n");

    while (1) 
    {
        ClientData* clientData = (ClientData*)malloc(sizeof(ClientData));
        clientData->clientSocket = accept(serverSocket, (struct sockaddr*)&clientAddr, &addrLen);

        if (clientData->clientSocket != INVALID_SOCKET) 
        {
            clientCount++; // Увеличиваем счетчик клиентов
            clientData->clientId = clientCount; // Присваиваем идентификатор клиенту
            printf("Клиент %d подключен.\n", clientData->clientId);
            CreateThread(NULL, 0, ClientHandler, clientData, 0, NULL);
        }
    }

    // Освобождение ресурсов
    closesocket(serverSocket);
    WSACleanup();
    return 0;
}