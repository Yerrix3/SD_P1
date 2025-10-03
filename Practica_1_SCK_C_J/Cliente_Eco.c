#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>  // Para Windows
//#include <unstio.h>
// #include <netinet/in.h>
// #include <arpa/inet.h>
// Esta línea le dice al compilador que enlace con la librería ws2_32.lib
// que contiene las funciones de sockets para Windows
#pragma comment(lib, "ws2_32.lib")
#define BUFFER_SIZE 1024  // Tamaño máximo del buffer para recibir datos

int main(int argc, char *argv[]) {
    // 1. DECLARACIÓN DE VARIABLES
    WSADATA wsaData;           // Estructura que contiene info de Winsock
    SOCKET cliente_socket;     // Descriptor del socket (en Windows es tipo SOCKET)
    struct sockaddr_in servidor_addr;  // Estructura para dirección del servidor
    char buffer[BUFFER_SIZE];  // Buffer para almacenar datos recibidos
    char *mensaje = "Hola servidor";  // Mensaje que enviaremos
    int bytes_recibidos;       // Cantidad de bytes recibidos
    
    // 2. VALIDACIÓN DE ARGUMENTOS
    if (argc != 3) {
        printf("Uso: %s <IP> <Puerto>\n", argv[0]);
        printf("Ejemplo: %s 127.0.0.1 5000\n", argv[0]);
        return 1;
    }
    
    char *ip_servidor = argv[1];  // IP del servidor (ej: "127.0.0.1")
    int puerto = atoi(argv[2]);   // Puerto del servidor (ej: 5000)
    
    // 3. INICIALIZACIÓN DE WINSOCK (Solo Windows)
    // WSAStartup inicializa la librería Winsock
    // MAKEWORD(2, 2) indica que queremos usar Winsock versión 2.2
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        printf("Error inicializando Winsock\n");
        return 1;
    }
    
    // 4. CREACIÓN DEL SOCKET
    // socket() crea un endpoint de comunicación
    // AF_INET = Familia de direcciones IPv4
    // SOCK_STREAM = Socket de flujo (TCP)
    // 0 = Protocolo por defecto para SOCK_STREAM (TCP)
    cliente_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (cliente_socket == INVALID_SOCKET) {
        printf("Error creando socket\n");
        WSACleanup();  // Limpiar Winsock
        return 1;
    }
    
    // 5. CONFIGURACIÓN DE LA DIRECCIÓN DEL SERVIDOR
    servidor_addr.sin_family = AF_INET;           // Familia IPv4
    servidor_addr.sin_port = htons(puerto);       // Puerto en formato de red
    servidor_addr.sin_addr.s_addr = inet_addr(ip_servidor);  // IP del servidor
    
    // 6. CONEXIÓN AL SERVIDOR
    // connect() establece la conexión con el servidor
    if (connect(cliente_socket, (struct sockaddr*)&servidor_addr, sizeof(servidor_addr)) == SOCKET_ERROR) {
        printf("Error conectando al servidor %s:%d\n", ip_servidor, puerto);
        closesocket(cliente_socket);  // Cerrar socket
        WSACleanup();                 // Limpiar Winsock
        return 1;
    }
    
    printf("Conectado al servidor %s:%d\n", ip_servidor, puerto);
    
    // 7. ENVÍO DE MENSAJE AL SERVIDOR
    printf("Enviando mensaje: %s\n", mensaje);
    
    // send() envía datos a través del socket
    // Primer send: envía el mensaje principal
    send(cliente_socket, mensaje, strlen(mensaje), 0);
    
    // Segundo send: envía el delimitador '\n' para que Java lo detecte
    send(cliente_socket, "\n", 1, 0);
    
    // 8. RECEPCIÓN DE RESPUESTA DEL SERVIDOR
    // recv() recibe datos del socket
    bytes_recibidos = recv(cliente_socket, buffer, BUFFER_SIZE - 1, 0);
    
    if (bytes_recibidos > 0) {
        buffer[bytes_recibidos] = '\0';  // Agregar terminador nulo para formar string válido
        printf("Respuesta del servidor: %s\n", buffer);
    } else {
        printf("Error recibiendo respuesta\n");
    }
    
    // 9. LIMPIEZA Y CIERRE
    closesocket(cliente_socket);  // Cerrar el socket
    WSACleanup();                 // Limpiar Winsock (solo Windows)
    
    return 0;
}