/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   doors_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brendos- <brendos-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 18:00:00 by brendos-          #+#    #+#             */
/*   Updated: 2026/08/09 18:00:00 by brendos-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

char	*map_charset(void)
{
	return ("01NSEWD ");
}

void	load_door_texture(t_cub *cub)
{
	load_one_texture(cub, TEX_DOOR, DOOR_TEX_PATH);
}

static char	cell_ahead(t_cub *cub, t_vec_i *cell)
{
	cell->x = (int)(cub->player.pos.x + cub->player.dir.x);
	cell->y = (int)(cub->player.pos.y + cub->player.dir.y);
	if (cell->x < 0 || cell->y < 0)
		return (CELL_WALL);
	if (cell->y >= cub->map.size.y || cell->x >= cub->map.size.x)
		return (CELL_WALL);
	return (cub->map.grid[cell->y][cell->x]);
}

void	toggle_door(t_cub *cub)
{
	t_vec_i	cell;
	char	target;

	target = cell_ahead(cub, &cell);
	if (target == DOOR_SHUT)
		cub->map.grid[cell.y][cell.x] = DOOR_OPEN;
	else if (target == DOOR_OPEN)
		cub->map.grid[cell.y][cell.x] = DOOR_SHUT;
}
