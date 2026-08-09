/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_color.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brendos- <brendos-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 13:25:08 by brendos-          #+#    #+#             */
/*   Updated: 2026/08/09 18:00:00 by brendos-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

/*
** Reads one colour channel without allocating anything. Rejects an
** empty field, a non numeric value and anything above 255. The range
** check sits inside the loop so the int can never overflow, however
** absurd the input is.
*/
static int	read_channel(t_cub *cub, char *s, int *i)
{
	int	value;
	int	digits;

	value = 0;
	digits = 0;
	while (s[*i] >= '0' && s[*i] <= '9')
	{
		value = value * 10 + (s[*i] - '0');
		if (value > 255)
			exit_error(cub, "colour channel out of the 0-255 range", s);
		digits++;
		(*i)++;
	}
	if (digits == 0)
		exit_error(cub, "missing or non numeric colour channel", s);
	return (value);
}

/*
** Format required by the subject: R,G,B with the three channels in
** [0,255]. Packed into the 0xRRGGBB integer MiniLibX expects.
*/
void	parse_color(t_cub *cub, char *str, int *dst)
{
	int	i;
	int	red;
	int	green;
	int	blue;

	i = 0;
	red = read_channel(cub, str, &i);
	if (str[i] != ',')
		exit_error(cub, "colour must be written as R,G,B", str);
	i++;
	green = read_channel(cub, str, &i);
	if (str[i] != ',')
		exit_error(cub, "colour must be written as R,G,B", str);
	i++;
	blue = read_channel(cub, str, &i);
	if (str[i])
		exit_error(cub, "trailing characters after the R,G,B colour", str);
	*dst = (red << 16) | (green << 8) | blue;
}
