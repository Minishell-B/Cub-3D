/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brendos- <brendos-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 16:20:00 by brendos-          #+#    #+#             */
/*   Updated: 2026/08/09 18:00:00 by brendos-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	free_str_array(char **arr)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (arr[i])
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}

/*
** A line counts as blank when it holds nothing but spaces and tabs.
*/
int	is_blank_line(char *s)
{
	int	i;

	if (!s)
		return (1);
	i = 0;
	while (s[i])
	{
		if (s[i] != ' ' && s[i] != '\t')
			return (0);
		i++;
	}
	return (1);
}

/*
** A map line starts with '0' or '1', ignoring indentation. An element
** identifier always starts with a letter, so this tells the two
** regions of the file apart. Without it, a missing element would make
** the parser treat the first map line as configuration and complain
** about that line instead of reporting the missing element.
*/
int	is_map_line(char *s)
{
	int	i;

	i = 0;
	while (s[i] == ' ' || s[i] == '\t')
		i++;
	return (s[i] == CELL_FLOOR || s[i] == CELL_WALL);
}

/*
** Strips the '\n' left by get_next_line and also the '\r' of files
** saved on Windows. Without it a texture path would carry a trailing
** '\r' and the open would fail.
*/
void	strip_eol(char *s)
{
	int	len;

	if (!s)
		return ;
	len = (int)ft_strlen(s);
	while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r'))
	{
		s[len - 1] = '\0';
		len--;
	}
}

/*
** A directory opens fine with O_RDONLY on Linux, but reading it fails
** with EISDIR. Since stat is not in the list of allowed functions,
** this is how a readable regular file is told apart from a directory.
*/
int	is_readable_file(char *file)
{
	int		fd;
	int		ret;
	char	buf[1];

	fd = open(file, O_RDONLY);
	if (fd < 0)
		return (0);
	ret = (int)read(fd, buf, 1);
	close(fd);
	if (ret < 0)
		return (0);
	return (1);
}
