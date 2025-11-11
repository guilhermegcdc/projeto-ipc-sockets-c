#ifndef CRYPTO_H
#define CRYPTO_H

/*
 * Criptografa ou descriptografa uma string no local (in-place)
 * usando uma cifra XOR com uma chave simples de um byte.
 *
 * @param message A string a ser processada.
 */
void process_message(char *message);

#endif // CRYPTO_H