/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brendos- <brendos-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 13:25:08 by brendos-          #+#    #+#             */
/*   Updated: 2026/08/09 18:00:00 by brendos-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

/*
** Builds the ray for screen column x. camera_x runs from -1 on the
** left edge to +1 on the right edge. delta_dist gets 1e30 when a
** direction component is zero, so the ray never advances on that axis.
*/
void	init_ray_math(t_cub *cub, int x)
{
	t_ray	*r;

	r = &cub->ray;
	r->camera_x = 2 * x / (double)W_WIDTH - 1;
	r->dir.x = cub->player.dir.x + cub->player.plane.x * r->camera_x;
	r->dir.y = cub->player.dir.y + cub->player.plane.y * r->camera_x;
	r->map.x = (int)cub->player.pos.x;
	r->map.y = (int)cub->player.pos.y;
	if (r->dir.x == 0)
		r->delta_dist.x = 1e30;
	else
		r->delta_dist.x = fabs(1.0 / r->dir.x);
	if (r->dir.y == 0)
		r->delta_dist.y = 1e30;
	else
		r->delta_dist.y = fabs(1.0 / r->dir.y);
}

void	draw_column(t_cub *cub, int x)
{
	cub->ray.tex_idx = get_wall_texture_index(cub);
	setup_texture_math(cub);
	draw_ceiling(cub, x);
	draw_wall(cub, x);
	draw_floor(cub, x);
}

void	raycast_engine(t_cub *cub)
{
	int	x;

	x = 0;
	while (x < W_WIDTH)
	{
		init_ray_math(cub, x);
		calc_step_side_dist(cub);
		perform_dda(cub);
		calc_wall_height(cub);
		draw_column(cub, x);
		x++;
	}
}
