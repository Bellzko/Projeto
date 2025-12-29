// Esse arquivo define as funções responsáveis por desenhar o jogo na tela
// Aqui fica apenas as declarações das funções

#ifndef RENDERER_H
#define RENDERER_H

#include "types.h"
#include "combat.h"
#include <allegro5/allegro_font.h>

// Dsenhar jogo:
// Responsável por desenhar toda a tela principal de combate: heroi, inimigo, barras de vida/ escudo, energia, cartas na mão pilha de descarte e instruções
void desenhar_jogo(ALLEGRO_FONT* fonte, const Combate* combate);

// Responsável por desenhar a tela final de vitória do jogo
void desenhar_tela_vitoria(ALLEGRO_FONT* fonte);

// Responsável por desenhar a tela final de derrota do jogo
void desenhar_tela_derrota(ALLEGRO_FONT* fonte, int combate);

#endif