//Aluna responsavel: Gabriele Gois de Moraes
// Funcoes de hash SHA-256: calcular o hash de um bloco, verificar se o hash e valido (hash[0] == 0) e imprimir o hash em hexadecimal.
#include "tipos.h"
#include <openssl/sha.h>
#include<stdio.h>
#ifndef CRIPTO_H
#define CRIPTO_H
//tive que alterar erro de digitação de SHA192_DIGEST_LENGTH para SHA256_DIGEST_LENGTH]
void calculaHash(const BlocoNaoMinerado *entrada, unsigned char saida[SHA256_DIGEST_LENGTH]);

unsigned int validaHash(const unsigned char hash[SHA256_DIGEST_LENGTH]);

void imprimeHashHexadecimal(FILE *txt, unsigned char hash[SHA256_DIGEST_LENGTH]);
#endif