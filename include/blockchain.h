//Erick Paiva Barbieri
#ifndef BLOCKCHAIN_H
#define BLOCKCHAIN_H

#include <stdio.h>
#include "tipos.h"
#include "carteira.h"
#include "cripto.h"
#include "gerador_numeros.h"

//inicia a estrutura da blockchain
void inicializaBlockchain(ControleListaPrincipal *blockchain);

BlocoMinerado *criaNoBloco(BlocoNaoMinerado bloco, const unsigned char hash[SHA256_DIGEST_LENGTH]);

void insereBlocoFim(ControleListaPrincipal *blockchain, BlocoNaoMinerado bloco, const unsigned char hash[SHA256_DIGEST_LENGTH]);

BlocoMinerado *buscaBloco(const ControleListaPrincipal *blockchain, unsigned int numeroBloco);

BlocoNaoMinerado criaBlocoGenesis(MTrand *gerador);

unsigned char preencherTransacoesBloco(BlocoNaoMinerado *bloco, unsigned int carteira[NUM_ENDERECO], NoEnderecoBitcoin **listaEnderecos, MTrand *gerador);

BlocoNaoMinerado criaBlocoNaoMinerado(unsigned int numeroBloco, const unsigned char hashAnterior[SHA256_DIGEST_LENGTH], unsigned int carteira[NUM_ENDERECO], NoEnderecoBitcoin **listaEnderecos, MTrand *gerador);

void minerarBloco(BlocoNaoMinerado *bloco, unsigned char hashSaida[SHA256_DIGEST_LENGTH]);

void gerarBlockchain(ControleListaPrincipal *blockchain, unsigned int carteira[NUM_ENDERECO], NoEnderecoBitcoin **listaEnderecos, MTrand *gerador);

void exportarBlockchainTxt(const ControleListaPrincipal *blockchain, const char *nomeArquivo);

#endif
