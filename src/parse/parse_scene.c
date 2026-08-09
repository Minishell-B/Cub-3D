/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_scene.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brendos- <brendos-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 16:20:00 by brendos-          #+#    #+#             */
/*   Updated: 2026/08/09 18:00:00 by brendos-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

/*
** The name must end in ".cub" and have something before the extension,
** so a file called exactly ".cub" is rejected.
*/
static int	valid_filename(char *file)
{
	int	len;

	len = (int)ft_strlen(file);
	if (len < 5)
		return (0);
	return (ft_strncmp(file + len - 4, ".cub", 5) == 0);
}

/*
** First pass: only counts the lines, so the array can be sized once
** and the second pass needs no realloc.
*/
static int	count_file_lines(char *file)
{
	int		fd;
	int		count;
	char	*line;

	fd = open(file, O_RDONLY);
	if (fd < 0)
		return (-1);
	count = 0;
	line = get_next_line(fd);
	while (line)
	{
		free(line);
		count++;
		line = get_next_line(fd);
	}
	close(fd);
	return (count);
}

/*
** Second pass: reads the n lines, already stripped of the line ending.
*/
static void	fill_lines(char **lines, char *file, int n)
{
	int	fd;
	int	i;

	fd = open(file, O_RDONLY);
	if (fd < 0)
		return ;
	i = 0;
	while (i < n)
	{
		lines[i] = get_next_line(fd);
		strip_eol(lines[i]);
		i++;
	}
	close(fd);
}

static char	**read_file_lines(t_cub *cub, char *file)
{
	char	**lines;
	int		count;

	count = count_file_lines(file);
	if (count <= 0)
		exit_error(cub, "scene file is empty or unreadable", file);
	lines = ft_calloc(count + 1, sizeof(char *));
	if (!lines)
		exit_error(cub, "allocation failed", NULL);
	cub->tmp_lines = lines;
	fill_lines(lines, file, count);
	return (lines);
}

/*
** Parsing order: check the name, read the whole file, read the six
** configuration elements, build the grid, validate the map and finally
** place the player.
*/
void	parse_scene(t_cub *cub, char *file)
{
	char	**lines;
	int		map_start;

	if (!valid_filename(file))
		exit_error(cub, "scene file must end with .cub", file);
	if (!is_readable_file(file))
		exit_error(cub, "missing file, unreadable file or directory", file);
	lines = read_file_lines(cub, file);
	map_start = parse_elements(cub, lines);
	parse_map(cub, lines, map_start);
	free_str_array(lines);
	cub->tmp_lines = NULL;
	validate_map(cub);
	init_player(cub);
}
