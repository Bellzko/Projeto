// Esse arquivo define a estrutura do jogador e as funcoes principais que o jogador usa

#ifndef PLAYER_H
#define PLAYER_H

#include "types.h"

// Tamanho maximo das pilhas do jogador 
#define MAX_BARALHO 100    // Tamanho máximo do baralho de compra
#define MAX_MAO 12         // Máximo de cartas smultâneas na mão
#define MAX_DESCARTE 100   // Máximo de cartas na pilha de descarte


// Struct do Heroi
typedef struct Heroi{
    int vida;
    int vida_maxima;
    int escudo;
    int energia;
    int energia_maxima;

    // Baralho de compra
    Carta baralho[MAX_BARALHO];
    int qtd_baralho;

    //Cartas na mão do jogador
    Carta mao[MAX_MAO];
    int qtd_mao;

    // Pilha de descarte (cartas já usadas)
    Carta descarte[MAX_DESCARTE];
    int qtd_descarte; // Contabiliza quantas cartas estão no descarte, essas serão a que iram voltar para a mão
} Jogador;


//  Funções do Jogador

// Inicializar o jogador (dar as caracteristicas do que define um jogador (heroi, vida, escudo, cartas, etc))
void inicializar_jogador(Jogador* j);

// Compra a quantidade de cartas do baralho para a mão, se acabar recicla o que estiver no descarte
void comprar_cartas(Jogador* j, int quantidade);

// Embaralha o descarte e volta todas as cartas do descarte de volta para o baralho, caso não tenha mais cartas
void embaralhar_descarte_no_baralho(Jogador* j);

// Instanciar o que seria o baralho do jogador, mais para seguir as normas do que seria um baralho do jogador (ATAQUE, DEFESA, ESPECIAL)
void adicionar_carta_ao_baralho(Jogador* j, Carta nova);

// Descarta a mão, todas as cartas que não foram usadas na rodada serão descartadas para a pilha de descarte (Especial e fim do turno jogador)
void descartar_mao(Jogador* j);

#endif
