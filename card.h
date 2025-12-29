// Programa que define as funções relacionadas as cartas
#ifndef CARD_H
#define CARD_H

#include "types.h"

// Cria uma carta aleatória (se tipo_forcado = -1, escolhe aleatório)
Carta criar_carta_aleatoria(int tipo_forcado);

// Cria uma carta com tipo e custos fixos
Carta criar_carta_tipo_custo(TipoCarta tipo, int custo_forcado);

// Embaralha um vetor de cartas
void embaralhar_baralho(Carta * Baralho, int tamanho);

#endif
