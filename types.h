// Esse programa tem como base definir o que é uma carta
// Definir  (Tipo, Custo, Valor)

#ifndef TYPES_H
#define TYPES_H

// Tipos possíveis de carta
typedef enum {
    ATAQUE,
    DEFESA,
    ESPECIAL
} TipoCarta;


// Estrutura que representa uma carta do jogo
typedef struct {
    TipoCarta tipo;   // ATAQUE, DEFESA ou ESPECIAL (struct)
    int       custo;  // Quantidade de energia necessária para usar: 0 a 3
    int       valor;  // Dano (se ataque) ou Escudo (se defesa)
} Carta;

#endif //Fim da definição do arquivo (isso é apenas para garantir que houve a definição na compilação do TYPES_H)