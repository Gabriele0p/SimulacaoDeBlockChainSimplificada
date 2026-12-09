//implementacao das operacoes de criacao, mineracao, encadeamento e exportacao da blockchain
//Erick Paiva

#include "blockchain.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

//complexidade O(1) atribuicoes diretas na estrutura de controle
void inicializaBlockchain(ControleListaPrincipal *blockchain)
{
    if(blockchain == NULL){
        return;
    }

    blockchain -> inicio = NULL;
    blockchain -> fim = NULL;
    blockchain -> qtd = 0;

}

//alocacao e copia do tamanho sha256etc...
BlocoMinerado *criaNoBloco(BlocoNaoMinerado bloco, const unsigned char hash[SHA256_DIGEST_LENGTH])
{
    BlocoMinerado *novoNo;
    novoNo = malloc(sizeof(BlocoMinerado));
    if(novoNo == NULL){
        return NULL;
    }
    //copia direta da struct dos valores internos e do hashanterior
    novoNo -> bloco = bloco;
    for(int i = 0; i < SHA256_DIGEST_LENGTH; i++){
        novoNo->hash[i] = hash[i];
    }
    novoNo -> prox = NULL;
    novoNo -> ant = NULL;
    return novoNo;

}

//insere no fim usando ponteiro fim complexidade O(1)
void insereBlocoFim(ControleListaPrincipal *blockchain, BlocoNaoMinerado bloco, const unsigned char hash[SHA256_DIGEST_LENGTH])
{
    BlocoMinerado *novoNo;

    if(blockchain == NULL){
        return;
    }

    novoNo = criaNoBloco(bloco, hash);
    if(novoNo == NULL){
        return;
    }
    //lista vazia inicio e fim apontam para o no primeiro
    if(blockchain->inicio == NULL){
        blockchain -> inicio = novoNo;
        blockchain -> fim = novoNo;

    } else {
        //se a lista ja tiver elementos, encadeia o no novo apos o atual fim
        novoNo->ant = blockchain->fim;
        blockchain -> fim -> prox = novoNo;
        blockchain -> fim = novoNo;
    }
    blockchain -> qtd++;
}

//funcao de busca percorrendo os n blocos da lista encadeada ate
//encontrar o que esta buscando complexidade O(n)
BlocoMinerado *buscaBloco(const ControleListaPrincipal *blockchain, unsigned int numeroBloco)
{
    BlocoMinerado *aux;
    if(blockchain == NULL || blockchain -> inicio == NULL){
        return NULL;
    }
    aux = blockchain -> inicio;

    while(aux!= NULL){
        if(aux -> bloco.numero == numeroBloco){
            return aux;
        }
        aux = aux -> prox;
    }

    return NULL;
}


BlocoNaoMinerado criaBlocoGenesis(MTrand *gerador){
    BlocoNaoMinerado inPrincipio;
    //zera a struct para garantir o nonce 0
    memset(&inPrincipio, 0, sizeof(BlocoNaoMinerado));
    inPrincipio.numero = 1;
    //copia apenas os caracteres da frase
    const char *frase = "The Times 03/Jan/2009 Chancellor on brink of second bailout for banks";
    memcpy(inPrincipio.data, frase, strlen(frase));
    inPrincipio.data[POS_MINERADOR_DATA] = sortear_miner(gerador);
    return inPrincipio;
}

unsigned char preencherTransacoesBloco(BlocoNaoMinerado *bloco, unsigned int carteira[NUM_ENDERECO], NoEnderecoBitcoin **listaEnderecos, MTrand *gerador){
    unsigned char qtdTransacoes;
    unsigned char minerador;
    unsigned int posData = 0;
    unsigned int tam;
    unsigned char origem;
    unsigned char destino;
    unsigned int quantidade;

    if(bloco == NULL || gerador == NULL){
        return 0;
    }
    //1o qtd de transacoes, 2o endereco do minerador
    qtdTransacoes = sorteio_ntransacoes(gerador);
    minerador = sortear_miner(gerador);
    bloco->data[POS_MINERADOR_DATA] = minerador;

    for(unsigned int i = 0; i < qtdTransacoes; i++){
        tam = tamLista(*listaEnderecos);

    if(tam == 0){
        //lista vazia gera transacao de valor 0 com origem aleatoria
        origem = sortear_origem(gerador);
        destino = sortear_destino(gerador);
        quantidade = 0;
    } else {
        unsigned int posSorteada = gerar_aleatorio_intervalo(gerador, 1, tam);
        NoEnderecoBitcoin *noEscolhido = Nno(*listaEnderecos, posSorteada);
        origem = noEscolhido->endereco;
        unsigned int saldoMax = noEscolhido->saldo;
        destino = sortear_destino(gerador);
        quantidade = sortear_bitcoins(gerador, saldoMax);
        //atualiza a carteira e a lista
        aplicarTransacao(carteira, listaEnderecos, origem, destino, quantidade);
    }
        //grava origem destino e valor
        bloco->data[posData] = origem;
        bloco->data[posData + 1] = destino;
        bloco->data[posData + 2] = (unsigned char)quantidade;
        posData += 3;
    }
    return qtdTransacoes;
}

BlocoNaoMinerado criaBlocoNaoMinerado(unsigned int numeroBloco, const unsigned char hashAnterior[SHA256_DIGEST_LENGTH], unsigned int carteira[NUM_ENDERECO], NoEnderecoBitcoin **listaEnderecos, MTrand *gerador){
    BlocoNaoMinerado novoBloco;
    memset(&novoBloco, 0, sizeof(BlocoNaoMinerado));
    novoBloco.numero = numeroBloco;
    memcpy(novoBloco.hashAnterior, hashAnterior, SHA256_DIGEST_LENGTH);
    preencherTransacoesBloco(&novoBloco, carteira, listaEnderecos, gerador);
    return novoBloco;
}

void minerarBloco(BlocoNaoMinerado *bloco, unsigned char hashSaida[SHA256_DIGEST_LENGTH]){
    if(bloco == NULL || hashSaida == NULL){
        return;
    }
    bloco->nonce = 0;
    //incrementa o non ate encontrar sha com 00
    while(1){
        calculaHash(bloco, hashSaida);
        if(validaHash(hashSaida) == 1){
            break;
        }
        bloco->nonce++;
    }
}

void gerarBlockchain(ControleListaPrincipal *blockchain, unsigned int carteira[NUM_ENDERECO], NoEnderecoBitcoin **listaEnderecos, MTrand *gerador){
    BlocoNaoMinerado blocoAtual;
    unsigned char hashAtual[SHA256_DIGEST_LENGTH];
    unsigned char hashAnterior[SHA256_DIGEST_LENGTH];

    if(blockchain == NULL || carteira == NULL || listaEnderecos == NULL || gerador == NULL){
        return;
    }
    inicializaBlockchain(blockchain);
    inicializaCarteira(carteira);
    *listaEnderecos = NULL;
    ini_gerador(gerador, SEMENTE_PADRAO);
    //montagem meneracao e encademanto do bloco Genesis
    blocoAtual = criaBlocoGenesis(gerador);
    minerarBloco(&blocoAtual, hashAtual);
    //recompensa de 50 btc apos ser validado
    recompensaMinerador(carteira, listaEnderecos, blocoAtual.data[POS_MINERADOR_DATA]);
    insereBlocoFim(blockchain, blocoAtual, hashAtual);
    memcpy(hashAnterior, hashAtual, SHA256_DIGEST_LENGTH);
    //montagem minecarao e encadeamento dos blocos 2 ate o total de blocos
    for(unsigned int i = 2; i <= TOTAL_BOLOCOS; i++){
        blocoAtual = criaBlocoNaoMinerado(i, hashAnterior, carteira, listaEnderecos, gerador);
        minerarBloco(&blocoAtual, hashAtual);
        recompensaMinerador(carteira, listaEnderecos, blocoAtual.data[POS_MINERADOR_DATA]);
        insereBlocoFim(blockchain, blocoAtual, hashAtual);
        memcpy(hashAnterior, hashAtual, SHA256_DIGEST_LENGTH);
    }

}

//percorrea lista uma unica vez
void exportarBlockchainTxt(const ControleListaPrincipal *blockchain, const char *nomeArquivo){
    FILE *arquivo;
    BlocoMinerado *aux;
    if(blockchain == NULL || nomeArquivo == NULL){
        return;
    }
    arquivo = fopen(nomeArquivo, "w");
    if (arquivo == NULL){
        return;
    }
    aux = blockchain->inicio;
    while (aux != NULL){
        fprintf(arquivo, "Bloco: %u\n", aux->bloco.numero);
        fprintf(arquivo, "Nonce: %u\n", aux->bloco.nonce);
        fprintf(arquivo, "Minerador: %u\n", aux->bloco.data[POS_MINERADOR_DATA]);
        fprintf(arquivo, "Hash Anterior: ");
        imprimeHashHexadecimal(arquivo, aux->bloco.hashAnterior);
        fprintf(arquivo, "\n");
        fprintf(arquivo, "Hash: ");
        imprimeHashHexadecimal(arquivo, aux->hash);
        fprintf(arquivo, "\n");

        if(aux->bloco.numero == 1){
            fprintf(arquivo, "Mensagem Genesis: %s\n", (char *)aux->bloco.data);
        } else {
            fprintf(arquivo, "Transacoes:\n");
            //percorre data de 3 em 3 ate a posicao 182
            for (int i = 0; i < TAM_DATA - 1; i += 3){
                if (aux->bloco.data[i] != 0 || aux->bloco.data[i + 1] != 0 || aux->bloco.data[i + 2] != 0){
                    fprintf(arquivo, "  Origem: %u | Destino: %u | Valor: %u\n", aux->bloco.data[i], aux->bloco.data[i + 1], aux->bloco.data[i + 2]);
                }
            }

        }
        aux = aux->prox;
    }
    fclose(arquivo);


}
