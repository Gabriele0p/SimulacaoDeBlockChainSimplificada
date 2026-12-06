#include "gerador_numeros.h"

//Recebe um ponteiro do tipo MTrand e a seed 1234567. Usa o ponteiro para fazer as alteracoes direto na struct, e chama o seedRand para gravar as 624 posicoes do vetor
void ini_gerador(MTrand *p, uint32_t seed){

    *p = seedRand(seed);
}

uint32_t gerar_aleatorio_intervalo(MTrand *m, uint32_t p, uint32_t q){
    return p + genRandLong(m) % (q-p+1);
}

unsigned char sorteio_ntransacoes(MTrand *p){
    return (unsigned char)gerar_aleatorio_intervalo(p, 0, 61);
}

unsigned char sortear_miner(MTrand *p){
    return (unsigned char)gerar_aleatorio_intervalo(p, 0, 255);
}

unsigned char sortear_destino(MTrand *p){
    return (unsigned char)gerar_aleatorio_intervalo(p, 0, 255);
}

unsigned char sortear_origem(MTrand *p){
    return (unsigned char)gerar_aleatorio_intervalo(p, 0, 255);
}

uint32_t sortear_bitcoins(MTrand *p, uint32_t bitcoins){
    return gerar_aleatorio_intervalo(p, 0, bitcoins);
}