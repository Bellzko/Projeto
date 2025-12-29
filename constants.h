#ifndef CONSTANTS_H
#define CONSTANTS_H

//  TAMANHO DA TELA 
#define LARGURA_TELA     1920
#define ALTURA_TELA      1080

//  CORES 
#define COR_FUNDO        al_map_rgb(15, 15, 35)

#define COR_HEROI        al_map_rgb(50, 200, 50)
#define COR_INIMIGO      al_map_rgb(200, 50, 50)

#define COR_ATAQUE       al_map_rgb(220, 60, 60)
#define COR_DEFESA       al_map_rgb(60, 120, 220)
#define COR_ESPECIAL     al_map_rgb(220, 200, 60)

#define COR_ENERGIA      al_map_rgb(0, 255, 255)

#define COR_TEXTO        al_map_rgb(255, 255, 255)
#define COR_CARTA_FUNDO  al_map_rgb(25, 25, 40)

//  POSIÇÕES E TAMANHOS 

// Heroi
#define HEROI_X          380
#define HEROI_Y          500
#define HEROI_RAIO       110

// Inimigo
#define INIMIGO1_X     1300
#define INIMIGO2_X      1700
#define INIMIGO_Y      550
#define INIMIGO_RAIO    100

// Intencao do inimigo
#define INTENT_X         0
#define INTENT_Y         -140
#define INTENT_RAIO      50

// Mao do jogador
#define MAO_Y_INICIO     780
#define MAO_Y_FIM       1050
#define CARTA_LARGURA    280
#define CARTA_ALTURA     300
#define CARTA_RAIO      20
#define ESPACO_CARTAS    300        

//  POSIÇÕES DE TEXTO 
#define TEXTO_TITULO_Y   120
#define TEXTO_STATUS_Y   180
#define TEXTO_INSTRUCAO_Y 650

// Pilhas (baralho e descarte) na esquerda

#define PILHA_X          120
#define PILHA_Y          700
#define PILHA_LARGURA     140
#define PILHA_ALTURA      200
#define PILHA_RAIO        15

#endif