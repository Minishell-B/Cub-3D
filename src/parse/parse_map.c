/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brendos- <brendos-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 13:25:08 by brendos-          #+#    #+#             */
/*   Updated: 2026/08/09 18:00:00 by brendos-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

/*
** Skips the blank lines that separate the elements from the map.
*/
static int	first_map_line(t_cub *cub, char **lines, int i)
{
	while (lines[i] && is_blank_line(lines[i]))
		i++;
	if (!lines[i])
		exit_error(cub, "no map found in the scene file", NULL);
	return (i);
}

/*
** Finds the last line holding content, then checks whether any blank
** line sits before it. Blank lines at the end of the file are fine,
** but a gap in the middle of the map is an error.
*/
static int	map_height(t_cub *cub, char **lines, int start)
{
	int	i;
	int	last;

	i = start;
	last = start - 1;
	while (lines[i])
	{
		if (!is_blank_line(lines[i]))
			last = i;
		i++;
	}
	i = start;
	while (i <= last)
	{
		if (is_blank_line(lines[i]))
			exit_error(cub, "blank line inside the map", NULL);
		i++;
	}
	return (last - start + 1);
}

static int	map_width(char **lines, int start, int height)
{
	int	width;
	int	len;
	int	i;

	width = 0;
	i = 0;
	while (i < height)
	{
		len = (int)ft_strlen(lines[start + i]);
		if (len > width)
			width = len;
		i++;
	}
	return (width);
}

/*
** Pads the row with spaces up to the widest line. Normalising the grid
** into a perfect rectangle simplifies everything downstream: collision,
** DDA and validation can index it without checking each row length.
*/
static char	*pad_line(t_cub *cub, char *src, int width)
{
	char	*out;
	int		i;

	out = malloc(width + 1);
	if (!out)
		exit_error(cub, "allocation failed", NULL);
	i = 0;
	while (src[i])
	{
		out[i] = src[i];
		i++;
	}
	while (i < width)
	{
		out[i] = ' ';
		i++;
	}
	out[width] = '\0';
	return (out);
}

void	parse_map(t_cub *cub, char **lines, int from)
{
	int	start;
	int	y;

	start = first_map_line(cub, lines, from);
	cub->map.size.y = map_height(cub, lines, start);
	cub->map.size.x = map_width(lines, start, cub->map.size.y);
	if (cub->map.size.x < 3 || cub->map.size.y < 3)
		exit_error(cub, "map is too small to be closed", NULL);
	cub->map.grid = ft_calloc(cub->map.size.y + 1, sizeof(char *));
	if (!cub->map.grid)
		exit_error(cub, "allocation failed", NULL);
	y = 0;
	while (y < cub->map.size.y)
	{
		cub->map.grid[y] = pad_line(cub, lines[start + y], cub->map.size.x);
		y++;
	}
}
