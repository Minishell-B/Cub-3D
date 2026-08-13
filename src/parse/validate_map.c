/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brendos- <brendos-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 16:20:00 by brendos-          #+#    #+#             */
/*   Updated: 2026/08/09 18:00:00 by brendos-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static void	check_chars(t_cub *cub)
{
	int	x;
	int	y;

	y = 0;
	while (y < cub->map.size.y)
	{
		x = 0;
		while (x < cub->map.size.x)
		{
			if (!ft_strchr(map_charset(), cub->map.grid[y][x]))
				exit_error(cub, "invalid character in the map", NULL);
			x++;
		}
		y++;
	}
}

static void	find_spawn(t_cub *cub)
{
	int	x;
	int	y;
	int	found;

	found = 0;
	y = 0;
	while (y < cub->map.size.y)
	{
		x = 0;
		while (x < cub->map.size.x)
		{
			if (ft_strchr("NSEW", cub->map.grid[y][x]))
			{
				found++;
				cub->player.pos.x = x + 0.5;
				cub->player.pos.y = y + 0.5;
				cub->player.orientation = cub->map.grid[y][x];
			}
			x++;
		}
		y++;
	}
	if (found != 1)
		exit_error(cub, "the map must hold exactly one player", NULL);
}

static void	check_cell(t_cub *cub, int x, int y)
{
	char	**grid;

	grid = cub->map.grid;
	if (x == 0 || y == 0)
		exit_error(cub, "the map is not closed by walls", NULL);
	if (x == cub->map.size.x - 1 || y == cub->map.size.y - 1)
		exit_error(cub, "the map is not closed by walls", NULL);
	if (grid[y - 1][x] == ' ' || grid[y + 1][x] == ' ')
		exit_error(cub, "the map is not closed by walls", NULL);
	if (grid[y][x - 1] == ' ' || grid[y][x + 1] == ' ')
		exit_error(cub, "the map is not closed by walls", NULL);
}

static void	check_closed(t_cub *cub)
{
	int	x;
	int	y;

	y = 0;
	while (y < cub->map.size.y)
	{
		x = 0;
		while (x < cub->map.size.x)
		{
			if (ft_strchr("0NSEW", cub->map.grid[y][x]))
				check_cell(cub, x, y);
			x++;
		}
		y++;
	}
}

void	validate_map(t_cub *cub)
{
	check_chars(cub);
	find_spawn(cub);
	check_closed(cub);
}
