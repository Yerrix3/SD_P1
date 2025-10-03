#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
//HERNANDEZ ARZATE JOB GERARDO
#pragma comment(lib, "ws2_32.lib")

#define BUFFER_SIZE 1024

int main() {
    WSADATA wsaData;
    SOCKET servidor_socket, cliente_socket;
    struct sockaddr_in servidor_addr, cliente_addr;
    int cliente_largo;
    char buffer[BUFFER_SIZE];
    int numero_recibido, numero_respuesta;
    
    // Inicializar Winsock
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        printf("Error inicializando Winsock\n");
        return 1;
    }
    
    // Crear socket del servidor
    servidor_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (servidor_socket == INVALID_SOCKET) {
        printf("Error creando socket\n");
        WSACleanup();
        return 1;
    }
    
    // Configurar dirección del servidor
    servidor_addr.sin_family = AF_INET;
    servidor_addr.sin_addr.s_addr = INADDR_ANY;
    servidor_addr.sin_port = htons(5000);  // PUERTO 5000
    
    // Enlazar socket
    if (bind(servidor_socket, (struct sockaddr*)&servidor_addr, sizeof(servidor_addr)) == SOCKET_ERROR) {
        printf("Error enlazando socket\n");
        closesocket(servidor_socket);
        WSACleanup();
        return 1;
    }
    
    // Escuchar conexiones
    if (listen(servidor_socket, 5) == SOCKET_ERROR) {
        printf("Error escuchando conexiones\n");
        closesocket(servidor_socket);
        WSACleanup();
        return 1;
    }
    
    printf("Servidor iniciado en puerto 5000...\n");
    printf("Esperando conexiones...\n");
    
    cliente_largo = sizeof(cliente_addr);
    
    // Aceptar conexión
    cliente_socket = accept(servidor_socket, (struct sockaddr*)&cliente_addr, &cliente_largo);
    if (cliente_socket == INVALID_SOCKET) {
        printf("Error aceptando conexión\n");
        closesocket(servidor_socket);
        WSACleanup();
        return 1;
    }
    
    printf("Cliente conectado: %s:%d\n", 
           inet_ntoa(cliente_addr.sin_addr), 
           ntohs(cliente_addr.sin_port));
    
    // Bucle principal CORREGIDO
    while (1) {
        // Limpiar buffer
        memset(buffer, 0, BUFFER_SIZE);
        
        // Recibir número del cliente
        int bytes_recibidos = recv(cliente_socket, buffer, BUFFER_SIZE - 1, 0);
        
        if (bytes_recibidos <= 0) {
            printf("Cliente desconectado o error de recepción\n");
            break;
        }
        
        buffer[bytes_recibidos] = '\0';
        numero_recibido = atoi(buffer);
        
        printf("Numero recibido del cliente: %d\n", numero_recibido);
        
        // Verificar si es 0 para terminar
        if (numero_recibido == 0) {
            printf("Cliente envió 0. Cerrando conexion...\n");
            break;
        }
        
        // Incrementar número en 1
        numero_respuesta = numero_recibido + 1;
        printf("Enviando respuesta: %d\n", numero_respuesta);
        
        // Convertir a string y ENVIAR CON DELIMITADOR \n
        sprintf(buffer, "%d\n", numero_respuesta);  // ¡AGREGAR \n AQUÍ!
        send(cliente_socket, buffer, strlen(buffer), 0);
    }
    
    // Cerrar conexiones
    closesocket(cliente_socket);
    closesocket(servidor_socket);
    WSACleanup();
    
    printf("Servidor terminado.\n");
    return 0;
}