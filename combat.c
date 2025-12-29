// Arquivo responsável por implementar as funcoes criadas
#include "combat.h"
#include "card.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>


// Inicialização do jogo
void iniciar_jogo(Combate* c) {
    //Zera toda a struct combate
    memset(c, 0, sizeof(Combate));

    // Inicializa atributos básicos do heroi
    inicializar_jogador(&c->jogador);


    // Criar baralho ( 10 Ataque, 8 Defesa e 2 Especiais)
    // 1- Zerar tudo, antes tentei fazer já como se tivesse mas dava problema entao melhor zerar tudo antes
    c->jogador.qtd_baralho = 0;
    c->jogador.qtd_mao = 0;
    c->jogador.qtd_descarte = 0;


    // 2-Primeiro Ataque (1x Custo 0, 3x Custo 1, 1x Custo 2, 1x Custo 3)
    adicionar_carta_ao_baralho(&c->jogador, criar_carta_tipo_custo(ATAQUE, 0)); // 1 de custo 0

    for (int i = 0; i < 3; i++) {
        adicionar_carta_ao_baralho(&c->jogador, criar_carta_tipo_custo(ATAQUE,1)); // 3 de custo 1
    }

    adicionar_carta_ao_baralho(&c-> jogador, criar_carta_tipo_custo(ATAQUE, 2)); // 1 de custo 2
    adicionar_carta_ao_baralho(&c-> jogador, criar_carta_tipo_custo(ATAQUE, 3)); // 1 de custo 3


    // temos 4 cartas restantes aleatórias
    for (int i = 0; i < 4; i++){
        int custo = rand() % 4;
        adicionar_carta_ao_baralho(&c->jogador, criar_carta_tipo_custo(ATAQUE, custo));
    }

    // 3- Defesa (1x custo 0, 3x custo 1, 1x custo , apenas 1x custo 3)
    adicionar_carta_ao_baralho(&c->jogador, criar_carta_tipo_custo(DEFESA, 0));

    for (int i = 0; i < 3; i++) {
        adicionar_carta_ao_baralho(&c->jogador, criar_carta_tipo_custo(DEFESA, 1));
    }

    adicionar_carta_ao_baralho(&c->jogador, criar_carta_tipo_custo(DEFESA, 2));
    adicionar_carta_ao_baralho(&c->jogador, criar_carta_tipo_custo(DEFESA, 3));

    // Temos 2 cartas restantes aleatórias
    for (int i = 0; i < 2; i++) {
        int custo = rand() % 3; 
        adicionar_carta_ao_baralho(&c->jogador, criar_carta_tipo_custo(DEFESA, custo));
    }

    // Especiais 2 cartas custo 0 ambas
    for (int i = 0; i < 2; i++) {
        adicionar_carta_ao_baralho(&c->jogador, criar_carta_tipo_custo(ESPECIAL, 0));
    }

    //Embaralhar o baralho
    embaralhar_baralho(c->jogador.baralho, c->jogador.qtd_baralho);

    // Base inicial do jogo
    c->combate_atual = 1;
    c->turno_jogador = true;
    c->carta_selecionada = -1;

    // Comecar o combate
    comecar_novo_combate(c);

}

// Inicio de cada combate
void comecar_novo_combate(Combate* c) {
    // Reset de selecao de alvo para cada vez que você usa uma carta etc
    c->escolhendo_alvo = false;
    c->carta_selecionada = -1;
    c->alvo_selecionado = 0;



    // Cria novos inimigos para o combate
    // inimigos[0] = fraco; inimigos[1] = forte (5% de chance)
    bool tem_forte = (rand() % 100) < 50;
    inicializar_inimigo(&c->inimigos[0], false);
    inicializar_inimigo(&c->inimigos[1], tem_forte);


  
    // Reseta estado momentâneo do jogador
    c->jogador.escudo = 0;
    c->jogador.energia = 3;

    // Junta tudo de volta no baralho para começar o combate
    // (mão + descarte voltam para a pilha de compras)
    for (int i = 0; i < c->jogador.qtd_mao; i++) {
        c->jogador.baralho[c->jogador.qtd_baralho++] = c->jogador.mao[i];
    }
    for (int i = 0; i < c->jogador.qtd_descarte; i++) {
        c->jogador.baralho[c->jogador.qtd_baralho++] = c->jogador.descarte[i];
    }
    c->jogador.qtd_mao = 0;
    c->jogador.qtd_descarte = 0;

    // Embaralha novamente e compra 5 cartas para a mão inicial do combate
    embaralhar_baralho(c->jogador.baralho, c->jogador.qtd_baralho);

    // Compra mão inicial do combate
    comprar_cartas(&c->jogador, 5);  // 5 na mão

    c->turno_jogador = true;
    sprintf(c->mensagem, "Combate %d", c->combate_atual);
}

//Acao do jogador 
void jogador_jogar_carta(Combate* c, int indice) {
    if (indice < 0 || indice >= c->jogador.qtd_mao) return;

    // Verifica se o jogador tem energia suficiente
    Carta carta = c->jogador.mao[indice];
    if (c->jogador.energia < carta.custo) return;

    // Para o custo de energia
    c->jogador.energia -= carta.custo;

    if (carta.tipo == ESPECIAL) {
        // Carta especial: descarta TODA a mão (incluindo ela mesma)
        descartar_mao(&c->jogador);
        // Compra 5 novas cartas
        comprar_cartas(&c->jogador, 5);
        return; //turno continua, mas mão já foi trocada
    }
    else if (carta.tipo == DEFESA) {
        // Aumenta o escudo
        c->jogador.escudo += carta.valor;

        // Manda a carta de defesa para o DESCARTE
        if (c->jogador.qtd_descarte < MAX_DESCARTE) {
            c->jogador.descarte[c->jogador.qtd_descarte++] = carta;
        }

        // Remove carta da mão
        for (int i = indice; i < c->jogador.qtd_mao - 1; i++) {
            c->jogador.mao[i] = c->jogador.mao[i + 1];
        }
        c->jogador.qtd_mao--;
    }

    else if (carta.tipo == ATAQUE) {
        // Ataque: só marca que está escolhendo alvo;
        c->escolhendo_alvo = true;
        c->carta_selecionada = indice;
        return;
    }
}

void terminar_turno_jogador(Combate* c) {
    // Descarte da mão atual
    descartar_mao(&c->jogador);
    // Compra até 5 cartas (reciclando descarte se necessário)
    comprar_cartas(&c->jogador, 5);
    // Reseta energia do heroi
    c->jogador.energia = 3;
    // passa a vez para os inimigos
    c->turno_jogador = false;
}

void turno_dos_inimigos(Combate* c) {
    // No início do turno dos inimigos, o escudo ANTERIOR deles desaparece
    for (int i = 0; i < 2; i++) {
        c->inimigos[i].escudo = 0;
    }
    // Cada inimigo vivo executa uma intencao do seu ciclo
    for (int i = 0; i < 2; i++) {
        Inimigo* ini = &c->inimigos[i];
        if (ini->vida <= 0) continue; // inimigo morto não faz nada

        // Pega a intenção atual e avança ciclicamente
        Carta acao = ini->intencoes[ini->intencao_atual];
        ini->intencao_atual = (ini->intencao_atual + 1) % ini->qtd_intencoes;

        if (acao.tipo == ATAQUE) {
            int dano = acao.valor;

            // Dano primeiro no ESCUDO do herói
            if (c->jogador.escudo >= dano) {
                c->jogador.escudo -= dano;
                dano = 0;
            } else {
                dano -= c->jogador.escudo;
                c->jogador.escudo = 0;
            }

            // Se sobrar dano, vai na VIDA
            if (dano > 0) {
                c->jogador.vida -= dano;
                if (c->jogador.vida < 0) c->jogador.vida = 0;
            }
        }
        else if (acao.tipo == DEFESA) {
            // Inimigo ganha escudo para o PRÓXIMO turno do jogador
            ini->escudo += acao.valor;
        }
    }

    // Fim do turno dos inimigos: escudo do herói some
    c->jogador.escudo = 0;

    // Verificamos se o jogador morreu 
    if (c->jogador.vida <= 0) {
        c->derrota = true;
        return;
    }

    // Verifica se ambos inimigos morreram (fim do combate e proximo)
    if (c->inimigos[0].vida <= 0 && c->inimigos[1].vida <= 0) {
        c->vitorias++;
        c->combate_atual++;

        if (c->vitorias >= 10) {
            c->vitoria_final = true;
        } else {
            comecar_novo_combate(c);
        }
    } else {
        // Se ainda há inimigos então volta para o jogador
        c->turno_jogador = true;
    }
}

// Consulta de estados do jogo atual
bool combate_terminou(Combate* c) {
    return c->vitoria_final || c->derrota;
}

bool jogador_venceu(Combate* c) {
    return c->vitoria_final;
}

bool jogador_perdeu(Combate* c) {
    return c->derrota;
}
