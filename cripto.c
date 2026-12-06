#include "cripto.h"
#include <openssl/sha.h>
#include <stddef.h>
#include <stdio.h>

void calculaHash(const BlocoNaoMinerado *entrada, unsigned char saida[SHA256_DIGEST_LENGTH]){
    //cast para ele tratar como byte e o ponteiro aponta para medir o bloco todo
    SHA256((const unsigned char *)entrada,sizeof(*entrada),saida);
}

unsigned int validaHash(const unsigned char hash[SHA256_DIGEST_LENGTH]){
    /*
    1- quando for válido
    0- quando for inválido
    */
    if(hash[0]==0) return 1;
    else return 0;
}

void imprimeHashHexadecimal(FILE *txt, unsigned char hash[SHA256_DIGEST_LENGTH]){
    for(int i=0; i<SHA256_DIGEST_LENGTH; i++){
        fprintf(txt, "%02x", hash[i]);
    }
}