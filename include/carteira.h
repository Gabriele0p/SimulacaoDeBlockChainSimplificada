//Aluna responsavel: Gabriele Gois de Moraes
/*Cuida dos saldos: inicializa a carteira (vetor de 256 enderecos) e manipula
 a lista encadeada de enderecos que possuem bitcoins (inserir, buscar,
remover, obter o n-esimo no, liberar). Tbm aplica transacoes e
recompensa o minerador, deixamdo carteira e lista coerentes.*/
#ifndef CARTEIRA_H
#define CARTEIRA_H
#include "tipos.h"

void inicializaCarteira(unsigned int carteira[NUM_ENDERECO]);

void insereInicio(NoEnderecoBitcoin **lista, unsigned char endereco, unsigned int saldo);
unsigned int tamLista(const NoEnderecoBitcoin *lista);//pode usar const pq é so leitura
NoEnderecoBitcoin *Nno(NoEnderecoBitcoin *lista, unsigned int posicao);//enesimo no
NoEnderecoBitcoin *buscaEndereco(NoEnderecoBitcoin *lista, unsigned char endereco);
void removeEndereco(NoEnderecoBitcoin **lista, unsigned char endereco);
void liberaLista(NoEnderecoBitcoin **lista);

void aplicarTransacao(unsigned int carteira[NUM_ENDERECO], NoEnderecoBitcoin **lista,unsigned char origem, unsigned char destino, unsigned int quantidade);

void recompensaMinerador(unsigned int carteira[NUM_ENDERECO], NoEnderecoBitcoin **lista,unsigned char enderecoMinerador);
#endif