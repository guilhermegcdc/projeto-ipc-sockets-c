#include "crypto.h"

// Defina sua chave secreta. Pode ser qualquer valor de byte.
// Lembre-se: esta é uma cifra de brinquedo apenas para fins acadêmicos.
#define SECRET_KEY 0xAB

void process_message(char *message) {
    if (!message) {
        return;
    }

    // Itera por cada caractere da string até o terminador nulo
    for (int i = 0; message[i] != '\0'; i++) {
        message[i] = message[i] ^ SECRET_KEY;
    }
}