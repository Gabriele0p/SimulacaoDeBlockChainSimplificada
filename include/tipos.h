// Define as constantes e as structs usadas em todo o projeto:
// bloco nao minerado, bloco minerado (lista encadeada), no da lista de enderecos com bitcoin e controle da lista principal.
//Aluna responsavel: Gabriele Gois de Moraes

#include<openssl/sha.h>
#ifndef TIPOS_H
#define TIPOS_H
#define NUM_ENDERECO 256
#define RECOMPENSA 50
#define TOTAL_BOLOCOS 500
#define TAM_DATA 184
#define POS_MINERADOR_DATA 183
#define MAX_TRANSACOES 61

typedef struct BlocoNaoMinerado{
    unsigned int numero;
    unsigned int nonce;
    unsigned char data[TAM_DATA];
    unsigned char hashAnterior[SHA256_DIGEST_LENGTH];
}BlocoNaoMinerado;

typedef struct BlocoMinerado{
    BlocoNaoMinerado bloco;
    unsigned char hash[SHA256_DIGEST_LENGTH];
    struct BlocoMinerado *prox;
    struct BlocoMinerado *ant;
} BlocoMinerado;

typedef struct NoEnderecoBitcoin{
    unsigned char endereco;
    unsigned int saldo;
    struct NoEnderecoBitcoin *prox;
} NoEnderecoBitcoin;

typedef struct ControleListaPrincipal{
    BlocoMinerado *inicio;
    BlocoMinerado *fim;
    unsigned int qtd;
}ControleListaPrincipal;

#endif