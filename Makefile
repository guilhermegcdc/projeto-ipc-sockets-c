# Compilador C
CC = gcc

# Flags de compilação: -Wall (todos os avisos), -Wextra (avisos extras), -g (debug)
CFLAGS = -Wall -Wextra -std=c99 -g

# Nome dos executáveis
TARGET_SERVER = server
TARGET_CLIENT = client

# Arquivos fonte
SERVER_SRCS = server.c crypto.c
CLIENT_SRCS = client.c crypto.c

# Arquivos objeto (compilados)
SERVER_OBJS = $(SERVER_SRCS:.c=.o)
CLIENT_OBJS = $(CLIENT_SRCS:.c=.o)

# Regra principal: compila tudo
all: $(TARGET_SERVER) $(TARGET_CLIENT)

# Regra para criar o servidor
$(TARGET_SERVER): $(SERVER_OBJS)
	$(CC) $(CFLAGS) -o $(TARGET_SERVER) $(SERVER_OBJS)

# Regra para criar o cliente
$(TARGET_CLIENT): $(CLIENT_OBJS)
	$(CC) $(CFLAGS) -o $(TARGET_CLIENT) $(CLIENT_OBJS)

# Regra genérica para compilar arquivos .c para .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Regra para limpar os arquivos compilados
clean:
	rm -f *.o $(TARGET_SERVER) $(TARGET_CLIENT)

.PHONY: all clean