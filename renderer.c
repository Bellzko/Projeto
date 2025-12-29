// Esse arquivo é responsável por desenhar tudo na tela usando o Allegro:
// Ela utiliza as 3 presentes em "render.h"
#include "renderer.h"
#include "constants.h"
#include <allegro5/allegro_primitives.h>
#include <stdio.h>



// Limpa a tela
// Mostra combate atual, energia, heroi (vida/ escudo), inimigo (vida/ escudo/ intencao), pilha de baralho / descarte e as cartas na mão do jogador.
void desenhar_jogo(ALLEGRO_FONT* fonte, const Combate* c) {
    // Fundo da tela
    al_clear_to_color(COR_FUNDO);

    //Indicador de combate atual
    char txt[50];
    sprintf(txt, "Combate: %d", c->combate_atual);
    al_draw_text(fonte, al_map_rgb(200,200,255), LARGURA_TELA/2, 80, ALLEGRO_ALIGN_CENTER, txt);

    //Energia
    for (int i = 0; i < 3; i++){
        ALLEGRO_COLOR cor = i < c->jogador.energia ? al_map_rgb(0, 255, 255) : al_map_rgb(50, 50, 50);
        al_draw_filled_circle(LARGURA_TELA - 250 + i * 80, 100, 40, cor);
        al_draw_circle(LARGURA_TELA - 250 + i * 80, 100, 40, al_map_rgb(0,200,200), 6);
        al_draw_text(fonte, COR_TEXTO, LARGURA_TELA/2 + 790, ALTURA_TELA/2 - 510, ALLEGRO_ALIGN_CENTER, "ENERGIA");
    }

    // Nome do heroi
    al_draw_text(fonte, COR_TEXTO, HEROI_X, HEROI_Y + 120, ALLEGRO_ALIGN_CENTER, "HEROI");

    // Heroi (Círculo)
    al_draw_filled_circle(HEROI_X, HEROI_Y, HEROI_RAIO, al_map_rgb(50,200,100));
    al_draw_circle(HEROI_X, HEROI_Y, HEROI_RAIO, al_map_rgb(0,255, 0), 8);

    // Barra de vida em cima:
    int vida_x1 = HEROI_X - 150;
    int vida_x2 = HEROI_X + 150;
    int vida_y1 = HEROI_Y + 140;
    int vida_y2 = HEROI_Y + 170;

    // Fundo da barra de vida + Barra de vida maior
    al_draw_filled_rectangle(vida_x1, vida_y1, vida_x2, vida_y2, al_map_rgb(15,15,30));
    al_draw_rectangle(vida_x1, vida_y1, vida_x2, vida_y2, al_map_rgb(0,255,0), 4);

    //Deixar a barra de vida proporcional a vida 
    float vp = 0.0f;
    if(c->jogador.vida_maxima > 0){
        vp = (float)c->jogador.vida / (float)c->jogador.vida_maxima;
        if(vp < 0) vp = 0;
        if(vp > 1) vp = 1;
    }

    // Preenchimento da barra de vida
    al_draw_filled_rectangle(vida_x1, vida_y1, vida_x1 + (vida_x2 - vida_x1)*vp, vida_y2, al_map_rgb(0, 220, 0));

    //Texto para representar a quantidade de vida do heroi atual e máxima
    sprintf(txt, "%d / %d", c->jogador.vida, c->jogador.vida_maxima);
    al_draw_text(fonte, COR_TEXTO, HEROI_X, vida_y1 + 3, ALLEGRO_ALIGN_CENTER, txt);


    // Barra de escudo em baixo (tamanho fixo, só aparece se tiver escudo)
    if(c->jogador.escudo > 0) {  // Condição para o escudo aparecer 
        int esc_x1 = vida_x1;
        int esc_x2 = vida_x2;
        int esc_y1 = vida_y2 + 5;
        int esc_y2 = esc_y1 + 20;

        // barra azul cheia
        al_draw_filled_rectangle(esc_x1, esc_y1, esc_x2, esc_y2, al_map_rgb(40, 80, 200));
        al_draw_rectangle(esc_x1, esc_y1, esc_x2, esc_y2, al_map_rgb(120, 180, 255), 3);

        // texto branco no centro indicando o valor do escudo
        sprintf(txt, "Escudo: %d", c->jogador.escudo);
        al_draw_text(fonte, COR_TEXTO, HEROI_X, esc_y1 + 2, ALLEGRO_ALIGN_CENTER, txt);
    }

    // Pilhas: Baralho e Descarte

    // Pilha de BARALHO:
    al_draw_filled_rounded_rectangle(PILHA_X - PILHA_LARGURA/2, PILHA_Y - PILHA_ALTURA/2,
                                     PILHA_X + PILHA_LARGURA/2, PILHA_Y + PILHA_ALTURA/2,
                                     PILHA_RAIO, PILHA_RAIO, al_map_rgb(40,40,200));
    sprintf(txt, "Baralho\n%d", c->jogador.qtd_baralho);
    al_draw_multiline_text(fonte, COR_TEXTO, PILHA_X, PILHA_Y - 40, 200, 40, ALLEGRO_ALIGN_CENTER, txt);

    // Pilha de DESCARTE:
    al_draw_filled_rounded_rectangle(PILHA_X - PILHA_LARGURA/2, PILHA_Y + PILHA_ALTURA/2 + 50,
                                     PILHA_X + PILHA_LARGURA/2, PILHA_Y + PILHA_ALTURA/2 + 250,
                                     PILHA_RAIO, PILHA_RAIO, al_map_rgb(80,40,40));
    sprintf(txt, "Descarte\n%d", c->jogador.qtd_descarte);
    al_draw_multiline_text(fonte, COR_TEXTO, PILHA_X, PILHA_Y + PILHA_ALTURA/2 + 110, 200, 40, ALLEGRO_ALIGN_CENTER, txt);

    //  INIMIGOS (vida + escudo + intenção) 
    int pos_x[2] = {INIMIGO1_X, INIMIGO2_X}; //Instanciação de 2 inimigos

    for (int i = 0; i < 2; i++) {
        const Inimigo* ini = &c->inimigos[i];
        if (ini->vida <= 0) continue;  // Se a vida do inimigo ficar <= 0 ele não aparece na tela

        // Destaque de alvo quando escolhendo
        if (c->escolhendo_alvo && i == c->alvo_selecionado)
            al_draw_circle(pos_x[i], INIMIGO_Y, INIMIGO_RAIO + 30, al_map_rgb(255,255,0), 12);

        // Cor do inimigo depende se ele for forte ou fraco
        ALLEGRO_COLOR cor_inimigo = ini->forte ? al_map_rgb(180,30,30) : COR_INIMIGO;
        al_draw_filled_circle(pos_x[i], INIMIGO_Y, INIMIGO_RAIO, cor_inimigo);

        // Texto que fica embaixo dos inimigos
        const char* nome = ini->forte ? "INIMIGO FORTE" : "Inimigo Fraco";
        al_draw_text(fonte, COR_TEXTO, pos_x[i], INIMIGO_Y + 100, ALLEGRO_ALIGN_CENTER, nome);

        // Barra de vida do inimigo
        int e_vida_x1 = pos_x[i] - 90;
        int e_vida_x2 = pos_x[i] + 90;
        int e_vida_y1 = INIMIGO_Y + 120;
        int e_vida_y2 = INIMIGO_Y + 140;

        al_draw_filled_rectangle(e_vida_x1, e_vida_y1, e_vida_x2, e_vida_y2, al_map_rgb(40,0,0));
        al_draw_rectangle(e_vida_x1, e_vida_y1, e_vida_x2, e_vida_y2, al_map_rgb(255,0,0), 3);

        // Deixar proporcional a vida do inimigo atual com a vida máxima
        float ep = 0.0f;
        if (ini->vida_maxima > 0) {
            ep = (float)ini->vida / (float)ini->vida_maxima;
            if (ep < 0.0f) ep = 0.0f;
            if (ep > 1.0f) ep = 1.0f;
        }
        al_draw_filled_rectangle(e_vida_x1, e_vida_y1,
                                 e_vida_x1 + (e_vida_x2 - e_vida_x1)*ep,
                                 e_vida_y2,
                                 al_map_rgb(200,0,0));

        sprintf(txt, "%d/%d", ini->vida, ini->vida_maxima);
        al_draw_text(fonte, COR_TEXTO, pos_x[i], e_vida_y1 + 1, ALLEGRO_ALIGN_CENTER, txt);

        // Barra de escudo do inimigo que fica abaixo da vida
        if (ini->escudo > 0) {
            int e_esc_x1 = e_vida_x1;
            int e_esc_x2 = e_vida_x2;
            int e_esc_y1 = e_vida_y2 + 4;
            int e_esc_y2 = e_esc_y1 + 16;

            al_draw_filled_rectangle(e_esc_x1, e_esc_y1, e_esc_x2, e_esc_y2, al_map_rgb(40,80,200));
            al_draw_rectangle(e_esc_x1, e_esc_y1, e_esc_x2, e_esc_y2, al_map_rgb(120,180,255), 2);

            sprintf(txt, "Esc: %d", ini->escudo);
            al_draw_text(fonte, COR_TEXTO, pos_x[i], e_esc_y1 + 1, ALLEGRO_ALIGN_CENTER, txt);
        }

        // Intenção do inimigo
        if (ini->qtd_intencoes > 0) {
            Carta intent = ini->intencoes[ini->intencao_atual];
            ALLEGRO_COLOR cor_int = intent.tipo == ATAQUE ? al_map_rgb(220, 60, 80) : al_map_rgb(60, 120, 220);

            al_draw_filled_circle(pos_x[i], INIMIGO_Y - 140, INTENT_RAIO, cor_int);
            al_draw_circle(pos_x[i], INIMIGO_Y - 140, INTENT_RAIO, al_map_rgb(255, 255, 255), 4);

            char intent_txt[10];
            sprintf(intent_txt, "%c %d", intent.tipo == ATAQUE ? 'A' : 'D', intent.valor);
            al_draw_text(fonte, al_map_rgb(255, 255, 255), pos_x[i], INIMIGO_Y - 140,
                         ALLEGRO_ALIGN_CENTER, intent_txt);
        }
    }

    // Cartas na mão do jogador
    for (int i = 0; i < c->jogador.qtd_mao; i++) {
        // offset para distribuir as cartas centralizadas na parte de baixo do jogador de forma proporcional a quantidade de cartas
        float offset = (i - c->jogador.qtd_mao / 2.0 + 0.5f) * ESPACO_CARTAS;
        int cx = LARGURA_TELA/2 + (int)offset;
        bool sel = (i == c->carta_selecionada && c->turno_jogador && !c->escolhendo_alvo);
        bool pode = c->jogador.energia >= c->jogador.mao[i].custo;
        int y = sel ? MAO_Y_INICIO - 80 : MAO_Y_INICIO;

        // Borda depende do tipo da carta (Ataque, Defesa, Especial)
        ALLEGRO_COLOR borda = (c->jogador.mao[i].tipo == ATAQUE) ? COR_ATAQUE :
                              (c->jogador.mao[i].tipo == DEFESA) ? COR_DEFESA : COR_ESPECIAL;

        // Caso o jogador não tenha energia deixa o fundo da carta cinza
        ALLEGRO_COLOR fundo = pode ? COR_CARTA_FUNDO : al_map_rgb(60, 60, 60);
        al_draw_filled_rounded_rectangle(cx - CARTA_LARGURA/2, y, cx + CARTA_LARGURA/2, y + CARTA_ALTURA,
                                         CARTA_RAIO, CARTA_RAIO, fundo);

        ALLEGRO_COLOR borda_real = pode ? borda : al_map_rgb(100, 100, 100);

        // Deixa a carta selecionada mais evidente, levantando ela e fica com a borda mais grossa
        al_draw_rounded_rectangle(cx - CARTA_LARGURA/2, y, cx + CARTA_LARGURA/2, y + CARTA_ALTURA,
                                  CARTA_RAIO, CARTA_RAIO, borda_real, sel ? 16.0f : 6.0f);

        const char* tipo = c->jogador.mao[i].tipo == ATAQUE ? "ATAQUE" :
                           c->jogador.mao[i].tipo == DEFESA ? "DEFESA" : "ESPECIAL"; //Ataque_especial
        
        sprintf(txt, "%s\n\nCusto: %d\nValor: %d",
                tipo, c->jogador.mao[i].custo, c->jogador.mao[i].valor);

        al_draw_multiline_text(fonte, COR_TEXTO, cx, y + 80, CARTA_LARGURA, 40,
                               ALLEGRO_ALIGN_CENTER, txt);
    }

    // Instruções de controle na tela 
    al_draw_text(fonte, al_map_rgb(200,255,100), LARGURA_TELA/2, ALTURA_TELA/2 - 350,
                 ALLEGRO_ALIGN_CENTER, "<- -> Escolhe a carta | ENTER joga a carta | Esc termina turno | Q sai | F11 fullscreen");
}

// Função para desenhar a tela de vitória na tela
void desenhar_tela_vitoria(ALLEGRO_FONT* fonte) {
    al_clear_to_color(al_map_rgb(0, 30, 0));
    al_draw_text(fonte, al_map_rgb(0,255,100), LARGURA_TELA/2, ALTURA_TELA/2 - 100,
                 ALLEGRO_ALIGN_CENTER, "VITÓRIA");
    al_draw_text(fonte, al_map_rgb(100,255,150), LARGURA_TELA/2, ALTURA_TELA/2,
                 ALLEGRO_ALIGN_CENTER, "Você venceu todas os combates!");
}

// Função para desenhar a tela de deerrota na tela
void desenhar_tela_derrota(ALLEGRO_FONT* fonte, int combate) {
    al_clear_to_color(al_map_rgb(30, 0, 0));
    al_draw_text(fonte, al_map_rgb(255,60,60), LARGURA_TELA/2, ALTURA_TELA/2 - 80,
                 ALLEGRO_ALIGN_CENTER, "DERROTA");
    char txt[50];
    sprintf(txt, "Morreu no combate %d", combate);
    al_draw_text(fonte, al_map_rgb(255,150,150), LARGURA_TELA/2, ALTURA_TELA/2 + 30,
                 ALLEGRO_ALIGN_CENTER, txt);
}
