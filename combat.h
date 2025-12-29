// Esse arquivo define a estrutura e o estado do jogo de combate 
#ifndef COMBATE_H
#define COMBATE_H

#include "types.h"
#include "player.h"
#include "enemy.h"

typedef struct {
    Jogador jogador;
    Inimigo inimigos[2];
    int combate_atual;
    int vitorias;
    bool turno_jogador;
    bool vitoria_final;
    bool derrota;
    int carta_selecionada;
    int alvo_selecionado;
    bool escolhendo_alvo;
    char mensagem[100];
    //bool combate_descanso;
} Combate;

// Funções:

// Monta o baralho inicial e configura o primeiro combate
void iniciar_jogo(Combate* c);

// reseta inimigos e estado entre combates
void comecar_novo_combate(Combate* c);

// aplica o efeito da carta selecionada (ataque/ defesa)
void jogador_jogar_carta(Combate* c, int indice);

// descarta mão, compra nova mão e passa a vez do jogador
void terminar_turno_jogador(Combate* c);

//executa as intencoes dos inimigos (ataque/ defesa)
void turno_dos_inimigos(Combate* c);

// indica o estado atual do combate
bool combate_terminou(Combate* c);

//True se o jogador completou os 10 combates
bool jogador_venceu(Combate* c);

// True quando a vida do heroi chega a 0
bool jogador_perdeu(Combate* c);


#endif