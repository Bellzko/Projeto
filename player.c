// Arquivo responsável por implementar as funções relacionadas ao Jogador

#include "player.h"
#include "card.h"
#include <stdlib.h>
#include <string.h>



// Inicializar jogador, ou seja, dar vida, energia, escudo e zerar os contadores de baralho, mão e descarte e montagem do baralho inicial
void inicializar_jogador(Jogador* j) {


    // Status inicial do Heroi
    j->vida = j->vida_maxima = 100;
    j->energia = j->energia_maxima = 3;
    j->escudo = 0;

    //Zerar os contadodores do baralho, mao e descarte
    j->qtd_baralho = 0;
    j->qtd_mao = 0;
    j-> qtd_descarte =0;
}


// Adicionar uma carta no final do vetor baralho, se ainda houver espacoço
void adicionar_carta_ao_baralho(Jogador* j, Carta nova){
    if (j->qtd_baralho < MAX_BARALHO){
        j->baralho[j->qtd_baralho++] = nova;
    }
}

// Tenta comprar a quantidade de cartas, se o baralho acabar, recicla o descarte pro baralho e embaralha
// Para de comprar se a mão chegar em MAX_MAO ou se não houver mais carta
void comprar_cartas(Jogador* j, int quantidade) {
    for (int i = 0; i < quantidade && j->qtd_mao < MAX_MAO; i++) {
       
        // Se o baralho acabar, recicla o descarte
        if (j->qtd_baralho == 0) {

            // Move todas cartas do descarte para o baralho
            for (int k = 0; k < j->qtd_descarte; k++) {
                j->baralho[j->qtd_baralho++] = j->descarte[k];
            }
            j->qtd_descarte = 0;

            // Embaralha o baralho recarregado
            embaralhar_baralho(j->baralho, j->qtd_baralho);

            //Se não tiver mais carta nenhuma, não há mais carta para comprar
            if (j->qtd_baralho == 0) break;
        }
        // Compra 1 carta, remove do topo do baralho e coloca na mão
        j->mao[j->qtd_mao++] = j->baralho[--j->qtd_baralho];
    }
}


// Pega todas as cartas do descarte e joga de volta pro baralho e embaralha o baralho
void embaralhar_descarte_no_baralho(Jogador* j){

    // Copia tudo do descarte e colocar no baralho
    for(int i = 0; i < j->qtd_descarte; i++){
        j->baralho[j->qtd_baralho++] = j->descarte[i];
    }
    j->qtd_descarte = 0;

    // Embaralha o baralho, ou seja, depois que pegou tudo do descarte, nos embaralhamos o baralho de novo
    embaralhar_baralho(j->baralho, j->qtd_baralho);
}

//Move todas as cartas da mão para a pilha de descarte depois de uma rodada em que elas não foram usadas
// Uso para final de turno do jogador e também pela carta Especial
void descartar_mao(Jogador* j){
    for (int i = 0; i < j->qtd_mao; i++) {
        if (j->qtd_descarte < MAX_DESCARTE){
            j->descarte[j->qtd_descarte++] = j->mao[i];
        }
    }
    // Depois do descarte, a mão fica vazia, assim facilita na hora de colocar as caras de volta
    j->qtd_mao = 0;
}