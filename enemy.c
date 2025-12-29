// Arquivo responsável por implementar as funções relacionadas ao inimigos

#include "enemy.h"
#include "card.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Inicializar inimigos (colocar as caracteristicas deles da struct)
void inicializar_inimigo(Inimigo* ini, bool forte) {
    ini->forte = forte;

    if (forte){
        //Caracteristicas do inimigo forte
        ini->vida = ini->vida_maxima = 40 + rand() % 61; // 40 a 100 de vida
        ini->qtd_intencoes = 2 + (rand() % 2); // 2 ou 3 interacoes
    } else {
        // Caracteristicas do inimigo fraco
        ini->vida = ini->vida_maxima = 10 + rand() % 21; // 10 a 30 de vida
        ini-> qtd_intencoes = 1 + (rand() % 2); // 1 ou 2 interacoes
    }

    // Caracteristicas iniciais dos inimigos
    ini->escudo = 0;
    ini->intencao_atual = 0;

    // Preencher o vetor intencoes com ataque ou defesa
    gerar_intencoes(ini);
}

// Sorteia para cada posicao de vetores intencoes, se será ataque ou defesa, define se é fraco ou forte a intencao 
void gerar_intencoes(Inimigo* ini) {
    int num_ataques = 0; // conta a quantidade de ataques foram gerados
    int num_custo3 = 0; // conta quantas acoes de custo 3 já foram geradas

    for (int i = 0; i < ini->qtd_intencoes; i++){
        TipoCarta tipo;
        int custo;

        // Decidir a intencao do inimigo (ataque ou defesa) 2/3 ataque, 1/3 de defesa
        tipo = (rand() % 3 == 0) ? DEFESA : ATAQUE;


        if (ini->forte) {
            // Quando for inimigo forte (essas são as intencoes dele)
            custo = 1 + (rand() % 3); // 1,2,3

            // No máximo uma ação de custo 3
            if (custo == 3 && num_custo3 >= 1) {
                custo = 1 + (rand() % 2); // 1 ou 2
            }

        } else {
            // Inimigo fraco (custo 1 ou 0)
            custo = rand() % 2; // 0 ou 1
        }

        // Cria a Carta correspondente (tipo, custo, valor sorteado)
        Carta acao = criar_carta_tipo_custo(tipo, custo);

        // Guarda essa acao na lista de intencoes
        ini->intencoes[i] = acao;

        if(acao.tipo == ATAQUE) num_ataques++;
        if(acao.custo == 3) num_custo3; // Aqui contamos quantas custos 3 já existem, isso mais para proibir ter mais de 1 de custo 3
    }

    // Garantir que entre as intencoes há um ataque 
    if (num_ataques == 0) {
        int atq1 = rand() % ini->qtd_intencoes;
        int custo;

        if (ini->forte) {
            // Se for forte, foçamos um ataque de custo 1,2 ou 3
            custo = 1 + (rand() % 3); // Ataque entre 1 a 3 se for forte
            if (custo == 3 && num_custo3 >= 1) {
                // Precisa que tenhamos apenas uma de custo 3 
                custo = 1 + (rand() % 2); // 1 ou 2 deve ser a outra se for ataque custo 3
            }
        } else {
            custo = rand() % 2; // Se for fraco então o ataque é de custo de 0 a 1
        }

        ini->intencoes[atq1] = criar_carta_tipo_custo(ATAQUE, custo);
    }
}