/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brendos- <brendos-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 13:25:08 by brendos-          #+#    #+#             */
/*   Updated: 2026/08/09 18:00:00 by brendos-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

/*
** Sets the step direction (-1 or 1) and the initial distance to the
** first grid line, on each axis.
*/
void	calc_step_side_dist(t_cub *cub)
{
	t_ray	*r;
	t_vec_d	p;

	r = &cub->ray;
	p = cub->player.pos;
	if (r->dir.x < 0)
	{
		r->step.x = -1;
		r->side_dist.x = (p.x - r->map.x) * r->delta_dist.x;
	}
	else
	{
		r->step.x = 1;
		r->side_dist.x = (r->map.x + 1.0 - p.x) * r->delta_dist.x;
	}
	if (r->dir.y < 0)
	{
		r->step.y = -1;
		r->side_dist.y = (p.y - r->map.y) * r->delta_dist.y;
	}
	else
	{
		r->step.y = 1;
		r->side_dist.y = (r->map.y + 1.0 - p.y) * r->delta_dist.y;
	}
}

/*
** Emergency exit for the DDA. Without it, a ray escaping through a hole
** in the map would keep stepping and read past the grid until it
** segfaults.
*/
int	ray_out_of_map(t_cub *cub)
{
	t_ray	*r;

	r = &cub->ray;
	if (r->map.x < 0 || r->map.y < 0)
		return (1);
	if (r->map.y >= cub->map.size.y || r->map.x >= cub->map.size.x)
		return (1);
	return (0);
}

/*
** Advances the ray to the next grid line, on whichever axis is closer.
*/
static void	dda_step(t_ray *r)
{
	if (r->side_dist.x < r->side_dist.y)
	{
		r->side_dist.x += r->delta_dist.x;
		r->map.x += r->step.x;
		r->side = 0;
	}
	else
	{
		r->side_dist.y += r->delta_dist.y;
		r->map.y += r->step.y;
		r->side = 1;
	}
}

/*
** Steps from cell to cell until it hits something solid or leaves the
** map. Floor and open doors let the ray through; everything else stops
** it, including the space that surrounds an irregular maze.
*/
void	perform_dda(t_cub *cub)
{
	t_ray	*r;

	r = &cub->ray;
	r->hit = 0;
	r->hit_cell = CELL_WALL;
	while (r->hit == 0)
	{
		dda_step(r);
		if (ray_out_of_map(cub))
			r->hit = 1;
		else
		{
			r->hit_cell = cub->map.grid[r->map.y][r->map.x];
			if (r->hit_cell != CELL_FLOOR && r->hit_cell != DOOR_OPEN)
				r->hit = 1;
		}
	}
}

/*
** Fisheye-corrected distance, on-screen wall height and the exact hit
** point on the wall. The floors on perp_wall_dist and line_height keep
** a division by zero and an int overflow out of the way.
*/
void	calc_wall_height(t_cub *cub)
{
	t_ray	*r;

	r = &cub->ray;
	if (r->side == 0)
		r->perp_wall_dist = r->side_dist.x - r->delta_dist.x;
	else
		r->perp_wall_dist = r->side_dist.y - r->delta_dist.y;
	if (r->perp_wall_dist < MIN_DIST)
		r->perp_wall_dist = MIN_DIST;
	r->line_height = (int)(W_HEIGHT / r->perp_wall_dist);
	if (r->line_height < 1)
		r->line_height = 1;
	r->draw_start = -r->line_height / 2 + W_HEIGHT / 2;
	if (r->draw_start < 0)
		r->draw_start = 0;
	r->draw_end = r->line_height / 2 + W_HEIGHT / 2;
	if (r->draw_end >= W_HEIGHT)
		r->draw_end = W_HEIGHT - 1;
	if (r->side == 0)
		r->wall_x = cub->player.pos.y + r->perp_wall_dist * r->dir.y;
	else
		r->wall_x = cub->player.pos.x + r->perp_wall_dist * r->dir.x;
	r->wall_x -= floor(r->wall_x);
}
