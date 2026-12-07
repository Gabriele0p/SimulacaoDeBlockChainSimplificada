#include "carteira.h"
#include<stdlib.h>

void inicializaCarteira(unsigned int carteira[NUM_ENDERECO]){
    for(int i=0; i<NUM_ENDERECO; i++){
        carteira[i]=0;
    }
}

void insereInicio(NoEnderecoBitcoin **lista, unsigned char endereco, unsigned int saldo){
    NoEnderecoBitcoin *NovoNo=malloc(sizeof(NoEnderecoBitcoin));
    if(NovoNo==NULL) return;
    NovoNo->endereco=endereco;
    NovoNo->saldo=saldo;
    NovoNo->prox=*lista;
    *lista=NovoNo;
    
}

unsigned int tamLista(const NoEnderecoBitcoin *lista){
    if(lista==NULL) return 0;
    unsigned int tam=0;
    while(lista!=NULL){
        lista=lista->prox;
        tam++;
    }
    return tam;
}

/*devolve o n-ésimo nó da lista, contando a partir de 1. Ele devolve um ponteiro para esse nó 
(e não o valor do saldo ou do endereço), e NULL se a posição não existe*/
NoEnderecoBitcoin *Nno(NoEnderecoBitcoin *lista, unsigned int posicao){
    if(lista==NULL) return NULL;

    if(posicao==0) return NULL;
      for(unsigned int i=1; i<=posicao-1;i++){
        lista=lista->prox;
        if(lista==NULL) return NULL; //posicao maior que o tamanho
    }
    return lista;
}

NoEnderecoBitcoin *buscaEndereco(NoEnderecoBitcoin *lista, unsigned char endereco){
    while(lista!=NULL){
        if(lista->endereco==endereco) return lista;
        lista=lista->prox;
    }
    return NULL;//nao achei
}

void removeEndereco(NoEnderecoBitcoin **lista, unsigned char endereco){
   if(*lista==NULL) return;
   NoEnderecoBitcoin *noAnterior=NULL;
   NoEnderecoBitcoin *noAtual=*lista;
   while(noAtual!=NULL&&noAtual->endereco!=endereco){
    noAnterior=noAtual;
    noAtual=noAtual->prox;
   }
   if(noAtual==NULL) return;//não achou o endereço
   if(noAnterior==NULL){//nó achado é o cabeça
    *lista=noAtual->prox;
   }else{
    noAnterior->prox=noAtual->prox;
   }
   free(noAtual);
   noAtual=NULL;
}

/*libero removendo sempre a cabeça. Guardo o nó num ponteiro morto, 
avanço *lista para o próximo e só então dou free, 
para nunca ler prox de memória liberada*/

void liberaLista(NoEnderecoBitcoin **lista){
    while(*lista!=NULL){
        NoEnderecoBitcoin *morto=*lista;//atualizada a cada laço
        *lista=morto->prox;//cabeça avança        
        free(morto);
    }
    *lista=NULL;//eu sei que é redundante
}

void aplicarTransacao(unsigned int carteira[NUM_ENDERECO], NoEnderecoBitcoin **lista,unsigned char origem, unsigned char destino, unsigned int quantidade){
    if(quantidade==0) return;
    if(carteira[origem]<quantidade) return; //transação invalida
    if(origem==destino) return;//saldo liquido nao muda
    
    carteira[origem]-=quantidade;
    carteira[destino]+=quantidade;
   
    //ORIGEM
    if(carteira[origem]==0) removeEndereco(lista, origem);
    else {
        NoEnderecoBitcoin *noOrigem = buscaEndereco(*lista, origem);
        if(noOrigem != NULL)
            noOrigem->saldo=carteira[origem];
        
    }

    //DESTINO
    NoEnderecoBitcoin *noDestino =buscaEndereco(*lista,destino);
    if(noDestino != NULL){
        noDestino->saldo=carteira[destino];
    }else{
        insereInicio(lista, destino,carteira[destino]);
    }
}
void recompensaMinerador(unsigned int carteira[NUM_ENDERECO], NoEnderecoBitcoin **lista,unsigned char enderecoMinerador){
    carteira[enderecoMinerador]+=RECOMPENSA;
    NoEnderecoBitcoin *busca=buscaEndereco(*lista, enderecoMinerador);
    if(busca!=NULL){
        busca->saldo=carteira[enderecoMinerador];
    }else{
        insereInicio(lista, enderecoMinerador, carteira[enderecoMinerador]);
    }
}