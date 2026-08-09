/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotation.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brendos- <brendos-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 13:25:08 by brendos-          #+#    #+#             */
/*   Updated: 2026/08/09 18:00:00 by brendos-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

/*
** Applies the 2D rotation matrix to the direction vector and to the
** camera plane. Both must turn together or the field of view skews.
** A positive angle turns right, a negative one turns left. Taking the
** angle as a parameter is what lets the mouse reuse this function with
** a fractional step.
*/
void	rotate_camera(t_cub *cub, double angle)
{
	t_player	*p;
	double		old_dir_x;
	double		old_plane_x;

	p = &cub->player;
	old_dir_x = p->dir.x;
	old_plane_x = p->plane.x;
	p->dir.x = p->dir.x * cos(angle) - p->dir.y * sin(angle);
	p->dir.y = old_dir_x * sin(angle) + p->dir.y * cos(angle);
	p->plane.x = p->plane.x * cos(angle) - p->plane.y * sin(angle);
	p->plane.y = old_plane_x * sin(angle) + p->plane.y * cos(angle);
}
