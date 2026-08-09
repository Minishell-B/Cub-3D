/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_init.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brendos- <brendos-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 16:20:00 by brendos-          #+#    #+#             */
/*   Updated: 2026/08/09 18:00:00 by brendos-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

/*
** The camera plane is always perpendicular to the direction and 0.66
** long, which gives a field of view of about 66 degrees.
*/
static void	set_vectors(t_player *p, double dx, double dy)
{
	p->dir.x = dx;
	p->dir.y = dy;
	p->plane.x = -dy * 0.66;
	p->plane.y = dx * 0.66;
}

/*
** Aims the camera according to the spawn letter, then replaces that
** letter with floor in the grid, so the player cell becomes ordinary
** ground to collision and to the DDA.
** move_speed and rot_speed are left at zero on purpose: they are the
** per frame step, recomputed by update_delta_time before any movement
** can happen.
*/
void	init_player(t_cub *cub)
{
	if (cub->player.orientation == 'N')
		set_vectors(&cub->player, 0.0, -1.0);
	else if (cub->player.orientation == 'S')
		set_vectors(&cub->player, 0.0, 1.0);
	else if (cub->player.orientation == 'E')
		set_vectors(&cub->player, 1.0, 0.0);
	else
		set_vectors(&cub->player, -1.0, 0.0);
	cub->map.grid[(int)cub->player.pos.y][(int)cub->player.pos.x] = CELL_FLOOR;
}
