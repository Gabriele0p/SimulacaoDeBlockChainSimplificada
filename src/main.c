#include <stdio.h>
#include "tipos.h"
#include "blockchain.h"
#include "funcoes.h"

int main(void) {
    ControleListaPrincipal blockchain;
    unsigned int carteira[NUM_ENDERECO];
    NoEnderecoBitcoin *listaSaldos = NULL;
    MTrand gerador;

    printf("Gerando e minerando %d blocos da blockchain...\n", TOTAL_BOLOCOS);
    gerarBlockchain(&blockchain, carteira, &listaSaldos, &gerador);

    printf("Exportando blocos minerados para 'blockchain.txt'...\n");
    exportarBlockchainTxt(&blockchain, "blockchain.txt");

    printf("Simulacao concluida! Total de blocos na lista: %u\n", blockchain.qtd);
    exibeMenu(&blockchain, carteira, &listaSaldos);

    return 0;
}
