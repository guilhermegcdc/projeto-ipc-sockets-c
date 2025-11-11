#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include "crypto.h" // Inclui nossa função de criptografia

#define PORT 8080
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int server_fd, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE] = {0};

    // 1. Criar o socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        error("ERRO ao abrir o socket");
    }

    // 2. Configurar o endereço do servidor
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Aceita conexões de qualquer IP
    server_addr.sin_port = htons(PORT);

    // 3. Bind (Vincular) o socket ao endereço e porta
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("ERRO no bind");
    }

    // 4. Listen (Escutar) por conexões
    if (listen(server_fd, 5) < 0) {
        error("ERRO no listen");
    }
    printf("Servidor ouvindo na porta %d...\n", PORT);

    // 5. Accept (Aceitar) uma conexão
    client_socket = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
    if (client_socket < 0) {
        error("ERRO no accept");
    }
    printf("Cliente conectado!\n");

    // 6. Read (Ler) a mensagem do cliente
    int n = read(client_socket, buffer, BUFFER_SIZE - 1);
    if (n < 0) {
        error("ERRO ao ler do socket");
    }
    buffer[n] = '\0'; // Garante que a string seja terminada

    printf("Mensagem criptografada recebida: [");
    // Imprime bytes brutos, pois podem não ser texto legível
    for(int i = 0; i < n; i++) {
        printf("\\x%02hhX", buffer[i]);
    }
    printf("]\n");

    // 7. Descriptografar a mensagem
    process_message(buffer);

    printf("Mensagem descriptografada: %s\n", buffer);

    // 8. Fechar os sockets
    close(client_socket);
    close(server_fd);

    return 0;
}