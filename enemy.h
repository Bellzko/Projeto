//Programa reesponsável por definir a estrutura dos inimigos e as funções 
#ifndef ENEMY_H
#define ENEMY_H

#include "types.h"
#include <stdbool.h>

// Quantidade máxima de intencoes que o inimigo pode ter, nesse caso 3 para inimigos fortes
#define MAX_INTECOES 3


// Estrutura que representa um inimigo
typedef struct inimigos
{   
    //Estrutura básica dos inimigos
    int vida;
    int vida_maxima;
    int escudo;
    bool forte; //true = Inimigo Fote; false = Inimigo Fraco

    //Intencoes dos inimigos
    Carta intencoes[MAX_INTECOES];
    int qtd_intencoes;
    int intencao_atual;
} Inimigo;


// Funções dos inimigos

// Decide se ele é forte ou fraco, sorteia a vida, zera escudo e intencao atual do inimigo
void inicializar_inimigo(Inimigo* ini, bool forte);

// Coloca a intencao do inimigo em cima, indicando o que ele vai fazer 
void gerar_intencoes(Inimigo* ini);

#endif