// Programa que implementa a lógica de criacao do embaralhamento de cartas

#include "card.h"
#include <stdlib.h>
#include <time.h>


//Variavel para deixar certo a quantidade de cartas de cada tipo
Carta criar_carta_tipo_custo(TipoCarta tipo, int custo_forcado) {
    Carta c;
    c.tipo = tipo;

    // Definição de uma carta especial
    if (tipo == ESPECIAL) {
        c.custo = 0;
        c.valor = 0;
        return c;
    }

    // Para ataque e defesa, possuem custo e valores forcados 
    c.custo = custo_forcado;

    // Taxa de valor para o custo dela
    switch (c.custo) {
        case 0: c.valor = rand() % 5 + 1; break; // 1-5 Valor da carta (custo 0)
        case 1: c.valor = rand() % 6 + 5; break; // 5-10 Valor da carta (custo 1)
        case 2: c.valor = rand() % 6 + 10; break; // 10-15 Valor da carta (custo 2)
        case 3: c.valor = rand() % 16 + 15; break; // 15-30 Valor da carta (custo 3)
    }

    return c;
}

// Embaralha um vetor de cartas
void embaralhar_baralho(Carta* baralho, int tamanho){
    for (int i = 0; i < tamanho - 1; i++) {
        int j = i + rand() % (tamanho - i);
        Carta temp = baralho[i];
        baralho[i] = baralho[j];
        baralho[j] = temp;
    }
}