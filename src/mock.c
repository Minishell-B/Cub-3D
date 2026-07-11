#include "../include/cub3d.h"

/*
** Simula a entrega do Parse.
** entregar a struct EXATAMENTE neste formato.
parse provissório apagar depois.
*/
void	init_mock_data(t_cub *cub)
{
	// 1. Cores e Tamanho
	cub->map.ceil_color = 0x0A0A0C;
	cub->map.floor_color = 0x2D2828;
	cub->map.size.x = 6;
	cub->map.size.y = 5;

	// 2. O Labirinto (Alocado para simular o comportamento real)
	cub->map.grid = malloc(sizeof(char *) * (cub->map.size.y + 1));
	cub->map.grid[0] = ft_strdup("111111");
	cub->map.grid[1] = ft_strdup("100001");
	cub->map.grid[2] = ft_strdup("100001");
	cub->map.grid[3] = ft_strdup("100001");
	cub->map.grid[4] = ft_strdup("111111");
	cub->map.grid[5] = NULL;

	// 3. Posição Inicial do Jogador (No meio do mapa)
	// Adicionamos 0.5 para o jogador nascer no centro do bloco, não na linha da grade
	cub->player.pos.x = 3.5;
	cub->player.pos.y = 2.5;

	// 4. Vetor de Direção (Olhando para o Norte: y = -1)
	cub->player.dir.x = 0.0;
	cub->player.dir.y = -1.0;

	// 5. Plano da Câmera (FOV padrão de ~66 graus)
	// O plano deve ser sempre perpendicular à direção.
	cub->player.plane.x = 0.66;
	cub->player.plane.y = 0.0;
}