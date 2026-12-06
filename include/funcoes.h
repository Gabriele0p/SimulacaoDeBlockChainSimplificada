//Arquivo header com as funcoes solicitadas no enunciado (menu e procedimentos 1 a 7)
//Aluno: Vinicius Colturato de Almeida Laureano - 2816962

#include "tipos.h"
#ifndef FUNCOES_H
#define FUNCOES_H

// No da lista de numeros de blocos minerados por um endereco
typedef struct NoBlocoId{
    unsigned int numero;
    struct NoBlocoId *prox;
}NoBlocoId;


// No da lista principal do procedimento 6: Um unico no por endereco minerador
typedef struct NoMinerador{
    unsigned char endereco;
    NoBlocoId *blocos;
    struct NoMinerador *prox;
}NoMinerador;


// Menu com as opcoes 1 a 7 do enunciado 
void exibeMenu(ControleListaPrincipal *lista, unsigned int carteira[NUM_ENDERECO], NoEnderecoBitcoin **listaSaldos);


// 1) Imprime todos os campos de um bloco, dado o numero
void imprimeBlocoPorNumero(const ControleListaPrincipal *lista, unsigned int numero);

// 2) Imprime o numero e a quantidade de transacoes de cada bloco, do ultimo ate o primeiro
void imprimeQtdTransacoes(const ControleListaPrincipal *lista);

// 3) Imprime todos os campos dos N primeiros blocos minerados por um endereco
void imprimeNBlocosDoMinerador(const ControleListaPrincipal *lista, unsigned int n, unsigned char minerador);

// 4) Rollback dos blocos q...p em uma copia da carteira (Imprime a copia final)
void rollback(const ControleListaPrincipal *lista, unsigned int p, unsigned int q, const unsigned int carteira[NUM_ENDERECO]);

// 5) Copia os N primeiros blocos para um vet dinamico, ordena por nonce e imprime
void ordenaImprimeNonce(const ControleListaPrincipal *lista, unsigned int n);

// 6) Cria a lista de mineradores (Cada um com a sua lista de blocos) e consulta por endereco (Todos = -1)
void consultaBlocoPorMinerador(const ControleListaPrincipal *lista);

// 7) Desaloca todas as listas do projeto, imprimindo o numero de cada bloco antes de liberar
void desalocaTodasListas(ControleListaPrincipal *lista, NoEnderecoBitcoin **listaSaldos);

#endif