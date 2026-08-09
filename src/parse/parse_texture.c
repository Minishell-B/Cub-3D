/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_texture.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brendos- <brendos-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 13:25:08 by brendos-          #+#    #+#             */
/*   Updated: 2026/08/09 18:00:00 by brendos-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

/*
** The length given to ft_strncmp includes the '\0', so the comparison
** is exact: "NOX" or "N" do not match "NO".
*/
static int	element_id(char *id)
{
	if (ft_strncmp(id, "NO", 3) == 0)
		return (EL_NO);
	if (ft_strncmp(id, "SO", 3) == 0)
		return (EL_SO);
	if (ft_strncmp(id, "WE", 3) == 0)
		return (EL_WE);
	if (ft_strncmp(id, "EA", 3) == 0)
		return (EL_EA);
	if (ft_strncmp(id, "F", 2) == 0)
		return (EL_F);
	if (ft_strncmp(id, "C", 2) == 0)
		return (EL_C);
	return (-1);
}

static char	**texture_slot(t_cub *cub, int id)
{
	if (id == EL_NO)
		return (&cub->map.no_path);
	if (id == EL_SO)
		return (&cub->map.so_path);
	if (id == EL_WE)
		return (&cub->map.we_path);
	return (&cub->map.ea_path);
}

static void	store_element(t_cub *cub, int id, char *value)
{
	char	**slot;

	if (id == EL_F || id == EL_C)
	{
		if (id == EL_F)
			parse_color(cub, value, &cub->map.floor_color);
		else
			parse_color(cub, value, &cub->map.ceil_color);
		return ;
	}
	slot = texture_slot(cub, id);
	*slot = ft_strdup(value);
	if (!*slot)
		exit_error(cub, "allocation failed", NULL);
	if (!is_readable_file(*slot))
		exit_error(cub, "missing or unreadable texture", *slot);
}

/*
** Each element is an identifier followed by a single value, separated
** by one or more spaces. Any extra token is an error.
*/
static void	parse_one_element(t_cub *cub, char *line, int *seen)
{
	char	**token;
	int		id;

	token = ft_split(line, ' ');
	if (!token)
		exit_error(cub, "allocation failed", NULL);
	cub->tmp_split = token;
	if (!token[0])
		exit_error(cub, "invalid configuration line", line);
	id = element_id(token[0]);
	if (id < 0)
		exit_error(cub, "unknown element in scene file", token[0]);
	if (!token[1] || token[2])
		exit_error(cub, "malformed element", line);
	if (seen[id])
		exit_error(cub, "duplicate element", token[0]);
	seen[id] = 1;
	store_element(cub, id, token[1]);
	free_str_array(token);
	cub->tmp_split = NULL;
}

/*
** Reads the six elements, in any order, skipping blank lines. Returns
** the index of the first line after the last element: from there on,
** whatever remains is the map.
*/
int	parse_elements(t_cub *cub, char **lines)
{
	int	seen[EL_COUNT];
	int	found;
	int	i;

	ft_bzero(seen, sizeof(seen));
	found = 0;
	i = 0;
	while (lines[i] && found < EL_COUNT)
	{
		if (is_map_line(lines[i]))
			break ;
		if (!is_blank_line(lines[i]))
		{
			parse_one_element(cub, lines[i], seen);
			found++;
		}
		i++;
	}
	if (found < EL_COUNT)
		exit_error(cub, "missing elements (NO, SO, WE, EA, F, C)", NULL);
	return (i);
}
