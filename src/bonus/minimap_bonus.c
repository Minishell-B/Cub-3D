/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brendos- <brendos-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 17:10:00 by brendos-          #+#    #+#             */
/*   Updated: 2026/08/09 18:00:00 by brendos-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static void	draw_tile(t_cub *cub, int sx, int sy, int color)
{
	int	x;
	int	y;

	y = 0;
	while (y < MINI_TILE)
	{
		x = 0;
		while (x < MINI_TILE)
		{
			my_mlx_pixel_put(&cub->buffer, sx + x, sy + y, color);
			x++;
		}
		y++;
	}
}

/*
** Anything outside the grid, and any space, is drawn as void, so the
** outline of the maze is visible on the minimap.
*/
static int	cell_color(t_cub *cub, int mx, int my)
{
	char	cell;

	if (mx < 0 || my < 0)
		return (C_MINI_VOID);
	if (my >= cub->map.size.y || mx >= cub->map.size.x)
		return (C_MINI_VOID);
	cell = cub->map.grid[my][mx];
	if (cell == CELL_WALL)
		return (C_MINI_WALL);
	if (cell == DOOR_SHUT || cell == DOOR_OPEN)
		return (C_MINI_DOOR);
	if (cell == ' ')
		return (C_MINI_VOID);
	return (C_MINI_FLOOR);
}

/*
** Draws a window of MINI_RAD cells around the player, who always stays
** at the centre. That way a large map never overflows the screen.
*/
static void	draw_cells(t_cub *cub)
{
	t_vec_i	offset;
	t_vec_i	origin;
	t_vec_i	screen;

	origin.x = (int)cub->player.pos.x;
	origin.y = (int)cub->player.pos.y;
	offset.y = -MINI_RAD;
	while (offset.y <= MINI_RAD)
	{
		offset.x = -MINI_RAD;
		while (offset.x <= MINI_RAD)
		{
			screen.x = MINI_MARGIN + (offset.x + MINI_RAD) * MINI_TILE;
			screen.y = MINI_MARGIN + (offset.y + MINI_RAD) * MINI_TILE;
			draw_tile(cub, screen.x, screen.y,
				cell_color(cub, origin.x + offset.x, origin.y + offset.y));
			offset.x++;
		}
		offset.y++;
	}
}

/*
** The player is a square at the centre, with a short line pointing
** where the camera looks.
*/
static void	draw_player_marker(t_cub *cub, int cx, int cy)
{
	int	i;
	int	j;

	i = 0;
	while (i < MINI_TILE * 2)
	{
		my_mlx_pixel_put(&cub->buffer, cx + (int)(cub->player.dir.x * i),
			cy + (int)(cub->player.dir.y * i), C_MINI_PLAYER);
		i++;
	}
	i = -MINI_DOT;
	while (i <= MINI_DOT)
	{
		j = -MINI_DOT;
		while (j <= MINI_DOT)
		{
			my_mlx_pixel_put(&cub->buffer, cx + j, cy + i, C_MINI_PLAYER);
			j++;
		}
		i++;
	}
}

/*
** Toggled on and off with the M key.
*/
void	draw_minimap(t_cub *cub)
{
	int	center;

	if (!cub->minimap_on)
		return ;
	draw_cells(cub);
	center = MINI_MARGIN + MINI_RAD * MINI_TILE + MINI_TILE / 2;
	draw_player_marker(cub, center, center);
}
