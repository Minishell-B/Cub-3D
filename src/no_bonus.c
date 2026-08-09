/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   no_bonus.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brendos- <brendos-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 18:00:00 by brendos-          #+#    #+#             */
/*   Updated: 2026/08/09 18:00:00 by brendos-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

/*
** Do-nothing versions of the bonus hooks, compiled by "make". The real
** implementations live in src/bonus/ and are compiled by "make bonus".
** Keeping both behind the same prototypes means the mandatory build
** carries no bonus behaviour at all.
*/

/*
** Characters accepted inside the map by the mandatory parser, exactly
** the six listed in the subject plus the space.
*/
char	*map_charset(void)
{
	return ("01NSEW ");
}

void	draw_minimap(t_cub *cub)
{
	(void)cub;
}

void	setup_mouse(t_cub *cub)
{
	(void)cub;
}

void	load_door_texture(t_cub *cub)
{
	(void)cub;
}

void	toggle_door(t_cub *cub)
{
	(void)cub;
}
