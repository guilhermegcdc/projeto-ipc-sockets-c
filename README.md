# Projeto de IPC com Sockets e Criptografia Simples

**Aluno:** Guilherme Gabriel de Almeida Marques
**Instituição:** PUC GOIÁS
**Disciplina:** [Nome da sua Disciplina]
**Professor:** [Nome do seu Professor]

## 1. Descrição do Projeto

Este projeto demonstra uma implementação de Comunicação entre Processos (IPC) em linguagem C utilizando a API de Sockets. A aplicação segue um modelo cliente-servidor onde a comunicação é protegida por uma cifra simétrica simples (XOR).

O objetivo é ilustrar os seguintes conceitos:
* **Sockets:** Criação, `bind`, `listen`, `accept` (no servidor) e `connect` (no cliente).
* **Troca de Mensagens:** Uso de `read`/`write` (ou `recv`/`send`) para enviar dados.
* **Criptografia Simples:** Implementação de uma função de cifra XOR para criptografar a mensagem antes do envio e descriptografá-la no recebimento.

## 2. Estrutura dos Arquivos

O projeto está dividido nos seguintes arquivos:

* `server.c`: O código fonte do processo servidor. Ele espera por uma conexão, recebe uma mensagem criptografada, a descriptografa e a exibe no console.
* `client.c`: O código fonte do processo cliente. Ele define uma mensagem, a criptografa e a envia para o servidor.
* `crypto.h`: O arquivo de cabeçalho (header) que define a interface da nossa função de criptografia (`process_message`).
* `crypto.c`: A implementação da função de criptografia, que usa uma cifra XOR com uma chave estática.
* `Makefile`: Um arquivo de automação para facilitar a compilação do projeto.

## 3. Como Compilar

O projeto utiliza um `Makefile` para simplificar a compilação. Certifique-se de ter o `gcc` e o `make` instalados.

No terminal, dentro da pasta do projeto, execute o comando:

```bash
make
```

Isso irá compilar e gerar dois arquivos executáveis: `server` e `client`.

## 4. Como Executar

A execução deve ser feita em dois terminais separados.

### Terminal 1: Executar o Servidor

Primeiro, inicie o servidor. Ele ficará aguardando uma conexão.

```bash
./server
```
**Saída esperada:**
```
Servidor ouvindo na porta 8080...
```

### Terminal 2: Executar o Cliente

Com o servidor rodando, abra um segundo terminal e execute o cliente.

```bash
./client
```
**Saída esperada do Cliente:**
```
Conectado ao servidor!
Mensagem original: Esta e uma mensagem secreta para o professor!
Mensagem criptografada a ser enviada: [\xFD\xCD\xCC\xD0\xDF\xCF\xFD...etc]
```

### Resultado no Terminal 1 (Servidor)

Assim que o cliente se conectar e enviar a mensagem, o servidor irá processá-la e exibir o resultado:

**Saída esperada do Servidor:**
```
Servidor ouvindo na porta 8080...
Cliente conectado!
Mensagem criptografada recebida: [\xFD\xCD\xCC\xD0\xDF\xCF\xFD...etc]
Mensagem descriptografada: Esta e uma mensagem secreta para o professor!
```