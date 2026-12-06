//Arquivo header com a funcoes para gerar numeros aleatorios.
//Aluno responsavel: Pedro Stremel Barros Echeli

#ifndef GERADOR_NUMEROS_H
#define GERADOR_NUMEROS_H
#define STATE_VECTOR_LENGTH 624
#define STATE_VECTOR_M 397
#define SEMENTE_PADRAO 1234567

//struct para guardar o vetor de estado
typedef struct MTRand{
unsigned long mt[STATE_VECTOR_LENGTH];
int index;
}MTrand;

MTrand seedRand(unsigned long seed);

unsigned long genRandLong(MTrand *p);

void ini_gerador(MTrand *p, unsigned long seed);

unsigned long gerar_aleatorio_intervalo(MTrand *m, unsigned long p, unsigned long q);

unsigned char sorteio_ntransacoes(MTrand *p);

unsigned char sortear_miner(MTrand *p);

unsigned char sortear_destino(MTrand *p);

#endif