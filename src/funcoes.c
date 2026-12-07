#include<stdio.h>
#include<stdlib.h>
#include "funcoes.h"

//EXIBIR MENU
void exibeMenu(ControleListaPrincipal *lista, unsigned int carteira[NUM_ENDERECO], NoEnderecoBitcoin **listaSaldos){
    int opc;
    do{
        printf("\n======= MENU BLOCKCHAIN =======\n");
        printf("<1> Imprimir todos os campos de um bloco (por numero)\n");
        printf("<2> Imprimir a quantidade de transacoes de cada bloco (do ultimo ate o primeiro)\n");
        printf("<3> Imprimir os N primeiros blocos minerados por um endereco\n");
        printf("<4> Realiza o Rollback de blocos (p ate q)\n");
        printf("<5> Ordenar e imprimir os N primeiros blocos por nonce\n");
        printf("<6> Consultar blocos por endereco\n");
        printf("<7> Desalocar todas as listas e sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d",&opc);
        printf("===================================================\n");

         switch (opc) {
            case 1:{
                unsigned int num;
                printf("Informe o numero do bloco:\n");
                scanf("%u", &num);
                imprimeBlocoPorNumero(lista,num);
                break;
            } case 2:{
                imprimeQtdTransacoes(lista);
                break;
            }case 3:{
                unsigned int n;
                unsigned int minerador;
                printf("Informe a quantidade de N blocos:\n");
                scanf("%u",&n);
                printf("Informe o endereco do minerador (0 ate 255):\n");
                scanf("%u",&minerador);
                imprimeNBlocosDoMinerador(lista,n,(unsigned char)minerador);
                break;
            }case 4:{
                unsigned int p;
                unsigned int q;
                printf("Informe o bloco P (limite superior | mais recente):\n");
                scanf("%u",&p);
                printf("Informe o bloco Q (limite inferior, 0<=q<=p)");
                scanf("%u",&q);
                rollback(lista,p,q,carteira);
                break;
            }case 5:{
                unsigned int n;
                printf("Informe a quantidade de N blocos para ordenar por nonce:\n");
                scanf("%u",&n);
                ordenaImprimeNonce(lista,n);
                break;
            }case 6:{
                consultaBlocoPorMinerador(lista);
                break;
            }case 7:{
                desalocaTodasListas(lista, listaSaldos);
                printf("Listas desalocadas.\nEncerrando programa...\n");
                break;
            }default:{
                printf("Opcao Invalida! Tente novamente.\n");
                break;
            }
        }
    }while(opc != 7);
}
//1) Imprime todos campos do bloco
void imprimeBlocoPorNumero(const ControleListaPrincipal *lista, unsigned int num){
     if(lista == NULL || lista->inicio == NULL){ //testantaod para ver se a lista não esta vazia
        return;
    }
    BlocoMinerado *aux= lista->inicio; //aux vai percorrer a lista, lista(variavel) aponta para inicio que é o ponteiro que aponta diretamente para o primeiro bloco da lista
    while(aux != NULL){ // usamos aux != NULL pq ele vai percorrer toda a lista e chegar no ultimo Nò, onde prox tem o valor NULL
        
        if(aux->bloco.numero == num){ //aqui a gente verifica dentro do bloco se é o bloco desejado 
             //NUMERO
            printf("Numero Sequencial do Bloco: %u\n", aux->bloco.numero); //numero do bloco sequencial

            //NONCE 
            printf("Nonce: %u\n", aux->bloco.nonce);

             //DATA
            printf("Data: ");
            for(int i = 0; i <  TAM_DATA; i++ ){ //msm procedimento do for anterior, so que mostra as transações e o minerador
                 printf("%u ", aux-> bloco.data[i]);
            }
            printf("\n");

            //HASH ANTERIOR
             printf("Hash Anterior: ");
            for(int i = 0; i <  SHA256_DIGEST_LENGTH; i++ ){ //msm procedimento do for anterior, so que mostra o campo ANTERIOR do bloco
                 printf("%02x", aux-> bloco.hashAnterior[i]);
            }
            printf("\n");

            //HASH DO BLOCO
            printf("Hash: ");
            for(int i = 0; i < SHA256_DIGEST_LENGTH; i++){ //a condicao está verificando se i ja passou de todos os bytes do hash
                printf("%02x", aux-> hash[i]);//aux le oq esta na posicao i do hash, le as informacoes que ele guarda, que no final vira o IDENTIFICADOR do bloco
            }
            printf("\n");
            return;
        }
        aux = aux->prox;
    }
    printf("O bloco %u nao foi encontrado!\n", num);
}


//2)quantidade de transacoes, do ultimo ate o prim
void imprimeQtdTransacoes(const ControleListaPrincipal *lista ){
    if(lista == NULL || lista->fim == NULL){ //testantaod para ver se a lista não esta vazia
        return;
    }
    BlocoMinerado *aux = lista->fim; //como queremos imprimir do ultimo para o primeiro, aux vai apontar para o ultimo elemento da lista
    while(aux != NULL){
        unsigned int cont = 0;
        //NUMERO DO BLOCO
        printf("Numero Sequencial do Bloco: %u\n", aux->bloco.numero);

        if(aux->bloco.numero!=1){
                for(int i =0; i < TAM_DATA - 1; i+=3){ //i < 183 para o maximo de data e data[184]
                if((aux->bloco.data[i]) !=0 || (aux->bloco.data[i+1]) !=0 || (aux->bloco.data[i+2]) != 0 ){
                    cont++;
                }
            }
        }
        aux = aux->ant;
        printf("A quantidade de transacoes do bloco foi %u\n", cont);
    }
}

//3)Imprime os campos dos N primeiros blocos minerados
void imprimeNBlocosDoMinerador(const ControleListaPrincipal *lista, unsigned int n, unsigned char minerador){
    if(lista == NULL || lista->inicio == NULL || n ==0){ //testantaod para ver se a lista não esta vazia
        return;
    }
    BlocoMinerado *aux= lista->inicio; //aux vai percorrer a lista, lista(variavel) aponta para inicio que é o ponteiro que aponta diretamente para o primeiro bloco da lista
    unsigned int cont = 0;
    while(aux != NULL && cont < n){ // usamos aux != NULL pq ele vai percorrer toda a lista e chegar no ultimo Nò, onde prox tem o valor NULL e cont < n pq ele para quando chegarmo no valor de n que foi definido
        
        if(aux->bloco.data[TAM_DATA - 1] == minerador){ 
             //NUMERO
            printf("Numero Sequencial do Bloco: %u\n", aux->bloco.numero); //numero do bloco sequencial

            //NONCE 
            printf("Nonce: %u\n", aux->bloco.nonce);

             //DATA
            printf("Data: ");
            for(int i = 0; i <  TAM_DATA; i++ ){ //msm procedimento do for anterior, so que mostra as transações e o minerador
                 printf("%u ", aux-> bloco.data[i]);
            }
            printf("\n");

            //HASH ANTERIOR
             printf("Hash Anterior: ");
            for(int i = 0; i <  SHA256_DIGEST_LENGTH; i++ ){ //msm procedimento do for anterior, so que mostra o campo ANTERIOR do bloco
                 printf("%02x", aux-> bloco.hashAnterior[i]);
            }
            printf("\n");

            //HASH DO BLOCO
            printf("Hash: ");
            for(int i = 0; i < SHA256_DIGEST_LENGTH; i++){ //a condicao está verificando se i ja passou de todos os bytes do hash
                printf("%02x", aux-> hash[i]);//aux le oq esta na posicao i do hash, le as informacoes que ele guarda, que no final vira o IDENTIFICADOR do bloco
            }
            printf("\n");
            cont++;
        }
        aux = aux->prox;
    }
    if(cont == 0){
        printf("O minerador %u, nao minerou nenhum bloco!\n", minerador);
    }
}

//4)Rollback dos blocos, copia da carteira
void rollback(const ControleListaPrincipal *lista, unsigned int p, unsigned int q, const unsigned int carteira[NUM_ENDERECO]){
    if(lista == NULL || lista->fim== NULL || carteira == NULL){ //verificando se nao esta vazio 
        return;
    }
    if(q > p || p>lista->fim->bloco.numero){ //verificacao do que é pedido no enunciado
        printf("Intervalo invalido!");
        return;
    }
    unsigned int vet[NUM_ENDERECO]; //cria um vet do tamanho de NUM_ENDERECO
    BlocoMinerado *aux = lista -> fim;
    for(unsigned int i = 0; i < NUM_ENDERECO; i++){ //copiando as infos da carteira no vet
        vet[i]= carteira[i];
    }
     while(aux!=NULL){
        if(q<= aux->bloco.numero && aux->bloco.numero <= p){
            if(aux->bloco.numero != 1){
                    for(int i = 0; i<TAM_DATA - 1;i+=3){ //func que percorre o bvet
                       unsigned int origem = aux -> bloco.data[i];
                       unsigned int destino = aux -> bloco.data[i + 1];
                       unsigned int quantidade = aux -> bloco.data[i + 2];

                       vet[origem]+=quantidade;
                       vet[destino]-=quantidade;
                }
            }
            unsigned int minerador = aux -> bloco.data[TAM_DATA -1];
            vet[minerador] -=50;
        }
        aux = aux->ant;
     }
     for(unsigned int i =0; i<NUM_ENDERECO;i++){
         printf("Endereco %u: %u\n",i,vet[i]);
     }
}

//5)Copia dinamicamente n primeiros nlocos para um vet, e ordena pelo nonce
void ordenaImprimeNonce(const ControleListaPrincipal *lista, unsigned int n){
    if(lista == NULL || lista->inicio == NULL || n ==0){ //testantaod para ver se a lista não esta vazia
        return;
    }
    BlocoMinerado *vet = (BlocoMinerado *)malloc(n * sizeof(BlocoMinerado));
    if(vet == NULL){ //testando para ver o malloc conseguiu alocar o vet na memoria
        return;
    }
    BlocoMinerado *aux = lista->inicio;
    unsigned int cont = 0;
    while(aux != NULL && cont < n){ //procedimento onde copiamos os blocos em um vet de forma dinamica
        vet[cont] = *aux;
        aux = aux->prox;
        cont++;
    }

    //Ordenando os blocos pelo nonce
    //msm logica que o buble sort
    for(unsigned int i =0; i < cont; i++){
        for(unsigned int j=1; j< cont; j++){
            if(vet[j-1].bloco.nonce > vet[j].bloco.nonce){ //j-1 pq j começa em 1 ent temso q verificar a posi 0
                BlocoMinerado troca = vet[j];
                vet[j]=vet[j-1];
                vet[j-1]= troca;
            }
        }
    }

    //Imprimir os blocos
    for(unsigned int i =0; i<cont;i++){
        imprimeBlocoPorNumero(lista, vet[i].bloco.numero);//chamar a func ja feita na quest 1
        printf("\n");
    }
    //liberar a maemoria FREE
    free(vet);
}

//6)Cria lista de mineradores, e consulta por end (-1 é todos)
void consultaBlocoPorMinerador(const ControleListaPrincipal *lista){
     if(lista == NULL || lista->fim == NULL ){ //testantaod para ver se a lista não esta vazia
        return;
    }
    NoMinerador *listaMineradores = NULL; //LISTA DE ENDEREÇOS (bloco azul)
    BlocoMinerado *aux = lista -> fim; //como esta na imagem
    while(aux != NULL){
        unsigned char mineradorAtual = aux->bloco.data[TAM_DATA - 1];
        NoMinerador *p = listaMineradores;
        while(p != NULL && p->endereco != mineradorAtual){ //quando o endereço apontado por p foir igual minerador ele vai parar
            
            p = p -> prox; //vai ate o ultimo elemento 
        }
    
        if(p == NULL){ //fun p/ saber se ele chegou ao fim sem achar ninguém
            p = malloc(sizeof(NoMinerador));
            p->endereco = mineradorAtual;
            p->blocos = NULL;
            p->prox = listaMineradores;
            listaMineradores = p;    
        }

        NoBlocoId *pp = malloc(sizeof(NoBlocoId));
        pp->numero = aux->bloco.numero;
        pp->prox = p->blocos;
        p->blocos = pp;
        aux = aux->ant;
    }
        //variavies leitura
        int resposta;
        printf("Informe o endereço do minerador desejado ou (-1) para consultar todos:\n");
        scanf("%d", &resposta);
        NoMinerador *atual = listaMineradores;
        while(atual != NULL){
            if(resposta == -1 || resposta == atual->endereco){
                printf("Minerador %d: ",atual->endereco);
                NoBlocoId *b = atual ->blocos;
                while(b!=NULL){
                    printf("%d ",b->numero);
                    b = b->prox;
                }
            printf("\n");
            }
            atual = atual ->prox;
        }

    //liberar o malloc 
    while(listaMineradores != NULL){
        NoMinerador *tempMinerador = listaMineradores;
        NoBlocoId *b = tempMinerador ->blocos;

        while(b!=NULL){
            NoBlocoId *tempBloco = b;
            b = b->prox;
            free(tempBloco);
        }
        listaMineradores = listaMineradores -> prox;
        free(tempMinerador);
    }
}

//7)Desaloca as listas, imprimindo o num de cada bloco antes de liberar
void desalocaTodasListas(ControleListaPrincipal *lista, NoEnderecoBitcoin **listaSaldos){
    if(lista != NULL){
        BlocoMinerado *atual = lista->inicio;
        while(atual != NULL){
            BlocoMinerado *temp = atual;
            printf("Desalocando bloco %u\n",temp->bloco.numero);
            atual = atual->prox;
            free(temp);
        }
        lista ->inicio = NULL;
        lista -> fim = NULL;
    }
    if(listaSaldos != NULL){
        NoEnderecoBitcoin *saldoAtual = *listaSaldos;
        while(saldoAtual != NULL){
            NoEnderecoBitcoin *tempSaldo = saldoAtual;
            saldoAtual = saldoAtual -> prox;
            free(tempSaldo);
        }
        *listaSaldos = NULL;
    }
}
