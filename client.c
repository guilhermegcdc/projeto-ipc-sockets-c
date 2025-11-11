#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include "crypto.h" // Inclui nossa função de criptografia

#define PORT 8080
#define SERVER_IP "127.0.0.1" // localhost
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int client_fd;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE] = "Esta e uma mensagem secreta para o professor!";

    // 1. Criar o socket
    client_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (client_fd < 0) {
        error("ERRO ao abrir o socket");
    }

    // 2. Configurar o endereço do servidor
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Converte o endereço IP de string para binário
    if (inet_pton(AF_INET, SERVER_IP, &serv_addr.sin_addr) <= 0) {
        error("ERRO Endereco IP invalido");
    }

    // 3. Connect (Conectar) ao servidor
    if (connect(client_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error("ERRO na conexao");
    }
    printf("Conectado ao servidor!\n");

    // 4. Preparar e Criptografar a mensagem
    printf("Mensagem original: %s\n", buffer);
    
    process_message(buffer); // Criptografa
    
    printf("Mensagem criptografada a ser enviada: [");
    // Imprime bytes brutos, pois podem não ser texto legível
    for(int i = 0; buffer[i] != '\0'; i++) {
        printf("\\x%02hhX", buffer[i]);
    }
    printf("]\n");

    // 5. Send (Enviar) a mensagem
    if (write(client_fd, buffer, strlen(buffer)) < 0) {
        error("ERRO ao escrever no socket");
    }

    // 6. Fechar o socket
    close(client_fd);

    return 0;
}