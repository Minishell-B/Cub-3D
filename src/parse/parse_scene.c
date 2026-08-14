/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_scene.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: chagas <chagas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 16:20:00 by brendos-          #+#    #+#             */
/*   Updated: 2026/08/14 01:26:43 by chagas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static int	valid_filename(char *file)
{
	int	len;

	len = (int)ft_strlen(file);
	if (len < 5)
		return (0);
	return (ft_strncmp(file + len - 4, ".cub", 5) == 0);
}

static int	count_lines(char *file)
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
		count++;
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (count);
}

static void	fill_lines(t_cub *cub, char **lines, char *file, int n)
{
	int	fd;
	int	i;

	fd = open(file, O_RDONLY);
	if (fd < 0)
		exit_error(cub, "failed to reopen scene file", file);
	i = 0;
	while (i < n)
	{
		lines[i] = get_next_line(fd);
		if (!lines[i])
		{
			close(fd);
			exit_error(cub, "failed while reading scene file", file);
		}
		strip_eol(lines[i]);
		i++;
	}
	lines[i] = NULL;
	close(fd);
}

static char	**read_file_lines(t_cub *cub, char *file)
{
	char	**lines;
	int		count;

	count = count_lines(file);
	if (count <= 0)
		exit_error(cub, "scene file is empty or unreadable", file);
	lines = ft_calloc(count + 1, sizeof(char *));
	if (!lines)
		exit_error(cub, "allocation failed", NULL);
	cub->tmp_lines = lines;
	fill_lines(cub, lines, file, count);
	return (lines);
}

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
