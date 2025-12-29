// Programa responsável por: Inicializar o Allegro, criar a struct combate e iniciar jogo, instalar o teclado do jogador, lógica de turno e desenho
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>

#include "constants.h"
#include "combat.h"
#include "renderer.h"
#include <time.h>

int main() {
    //Semente do gerador de números, como não queremos que o jogo se repita, temos que os valores dentro dele deve ser aleatório toda vez que o jogador entrar
    srand(time(NULL));

    // Inicialização do Allegro
    al_init();
    al_init_primitives_addon();
    al_init_font_addon();
    al_install_keyboard();

    //Criar a janela do jogo
    ALLEGRO_DISPLAY* tela = al_create_display(LARGURA_TELA, ALTURA_TELA);
    al_set_window_title(tela, "Gustavo Virgílio - Trabalho Prático 2025.2");

    //Fonte do allegro
    ALLEGRO_FONT* fonte = al_create_builtin_font();

    // Fila de eventos (teclado, janela, etc)
    ALLEGRO_EVENT_QUEUE* fila = al_create_event_queue();
    al_register_event_source(fila, al_get_display_event_source(tela));
    al_register_event_source(fila, al_get_keyboard_event_source());


    // Estado principal do jogo
    Combate jogo;
    iniciar_jogo(&jogo); // Monta baralho inicial, criar inimigos, compra não inicial

    bool rodando = true;

    // Loop principal do jogo, ele funciona principal 
    while (rodando) {
        ALLEGRO_EVENT evento;
        al_wait_for_event(fila, &evento); //Espera algum evento acontecer(teclado ou fechar janela)


        // Aqui temos as instancições do teclado
        if (evento.type == ALLEGRO_EVENT_KEY_DOWN) {
            switch (evento.keyboard.keycode) {

                // F11
                case ALLEGRO_KEY_F11:
                    al_toggle_display_flag(tela, ALLEGRO_FULLSCREEN_WINDOW, true);
                    break;


                // ENTER
                case ALLEGRO_KEY_ENTER:
                case ALLEGRO_KEY_PAD_ENTER:
                    if (jogo.turno_jogador && !jogo.escolhendo_alvo) {
                        // Jogar uma carta da mão (não ataca o alvo ainda)
                        if (jogo.jogador.qtd_mao > 0) {
                            // Garante que o indice selecionado é válido
                            if (jogo.carta_selecionada < 0 ||
                                jogo.carta_selecionada >= jogo.jogador.qtd_mao) {
                                jogo.carta_selecionada = 0;
                            }
                            // A lógica da carta selecionada, ou seja, o que ela vai fazer (ATAQUE, DEFESA, ESPECIAL) 
                            jogador_jogar_carta(&jogo, jogo.carta_selecionada);
                        }
                    }
                    else if (jogo.escolhendo_alvo) {
                        // Jogador escolhe aqui qual inimigo será o alvo do ataque
                        Inimigo* alvo = &jogo.inimigos[jogo.alvo_selecionado];
                        int indice = jogo.carta_selecionada;


                        // Segurança extra: mão pode ter mudado
                        if (indice < 0 || indice >= jogo.jogador.qtd_mao) {
                            jogo.escolhendo_alvo = false;
                            jogo.carta_selecionada = -1;
                            break;
                        }
                        

                        Carta carta = jogo.jogador.mao[indice];
                        int dano = carta.valor;

                        if (alvo->vida > 0) {
                            // Primeiro ataca o ESCUDO do inimigo, depois a VIDA
                            if (alvo->escudo >= dano) {
                                alvo->escudo -= dano;
                                dano = 0;
                            } else {
                                dano -= alvo->escudo;
                                alvo->escudo = 0;
                            }

                            // Se ainda sobrou dano, aplica na vida
                            if (dano > 0) {
                                alvo->vida -= dano;
                                if (alvo->vida < 0) alvo->vida = 0;
                            }
                        }

                        // Carta de ataque vai para o DESCARTE
                        if (jogo.jogador.qtd_descarte < MAX_DESCARTE) {
                            jogo.jogador.descarte[jogo.jogador.qtd_descarte++] = carta;
                        }

                        // Remove carta da mão
                        for (int i = indice; i < jogo.jogador.qtd_mao - 1; i++) {
                            jogo.jogador.mao[i] = jogo.jogador.mao[i + 1];
                        }
                        jogo.jogador.qtd_mao--;

                        jogo.escolhendo_alvo = false;
                        jogo.carta_selecionada = -1;
                    }
                    break;

                // Seta esquerda
                case ALLEGRO_KEY_LEFT:
                    if (jogo.escolhendo_alvo) {
                        // Quando está escolhendo o alvo, escolhe o inimog 0
                        jogo.alvo_selecionado = 0;
                    } else if (jogo.turno_jogador && jogo.jogador.qtd_mao > 0) {
                        // Navega entre as cartas da mão
                        if (jogo.carta_selecionada < 0 ||
                            jogo.carta_selecionada >= jogo.jogador.qtd_mao) {
                            jogo.carta_selecionada = 0;
                        } else {
                            jogo.carta_selecionada =
                                (jogo.carta_selecionada - 1 + jogo.jogador.qtd_mao) %
                                jogo.jogador.qtd_mao;
                        }
                    }
                    break;

                // Seta direita
                case ALLEGRO_KEY_RIGHT:
                    if (jogo.escolhendo_alvo) {
                        // Quando está escolhendo alvo, escolhe o inimigo 1
                        jogo.alvo_selecionado = 1;
                    } else if (jogo.turno_jogador && jogo.jogador.qtd_mao > 0) {
                        // Navega entre as cartas da mão
                        if (jogo.carta_selecionada < 0 ||
                            jogo.carta_selecionada >= jogo.jogador.qtd_mao) {
                            jogo.carta_selecionada = 0;
                        } else {
                            jogo.carta_selecionada =
                                (jogo.carta_selecionada + 1) % jogo.jogador.qtd_mao;
                        }
                    }
                    break;

                // ESC
                case ALLEGRO_KEY_ESCAPE:
                    if (jogo.turno_jogador && !jogo.escolhendo_alvo) {
                        // Finaliza turno do jogador, descarta mão, compra mão, reseta energia
                        terminar_turno_jogador(&jogo);
                        //  Turno nos inimigos ativados
                        turno_dos_inimigos(&jogo);
                    }
                    break;

                // Q
                case ALLEGRO_KEY_Q:
                    rodando = false;
                    break;

                // SPACE 
                case ALLEGRO_KEY_SPACE:
                    jogo.inimigos[0].vida = jogo.inimigos[1].vida = 0;
                    break;

                // C -- Prova do Allegro*****
                case ALLEGRO_KEY_C:
                        int dano_sofrido = rand() % 3 + 1;
                        int sorteio_inimigo =rand() % 2;

                        jogo.inimigos[sorteio_inimigo];
                        jogo.inimigos[sorteio_inimigo].vida -= dano_sofrido;

                        break;

                // X
                case ALLEGRO_KEY_X:
                    jogo.jogador.vida = 1;
                    break;
            }
        }

        // Evento de fechar a janela do jogo no X
        if (evento.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            rodando = false;
        }

        // DESENHO
        if (jogador_venceu(&jogo)) {
            //Tela final de vitória (10 combates vencidos)
            desenhar_tela_vitoria(fonte);
        }
        else if (jogador_perdeu(&jogo)) {
            // Tela de derrota (heroi chegou a 0 de vida)
            desenhar_tela_derrota(fonte, jogo.combate_atual);
        }
        else {
            // Tela padrao de combate: heroi, inimigos, energia, etc
            desenhar_jogo(fonte, &jogo);
        }

        al_flip_display(); // Atualiza a tela
    }

    // Limpeza
    al_destroy_font(fonte);
    al_destroy_display(tela);
    al_destroy_event_queue(fila);

    return 0;
}
