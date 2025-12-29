# Aqui está apenas os programas que foram utilizados para compilar o jogo
game: main.c card.c player.c enemy.c combat.c renderer.c
	gcc main.c card.c player.c enemy.c combat.c renderer.c -o game.out -std=c99 -g \
	`pkg-config --cflags --libs allegro-5 allegro_primitives-5 allegro_font-5 allegro_ttf-5`

clean:
	rm -f game.out *.o