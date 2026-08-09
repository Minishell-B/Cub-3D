/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wall.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brendos- <brendos-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 13:25:08 by brendos-          #+#    #+#             */
/*   Updated: 2026/08/09 18:00:00 by brendos-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

/*
** Picks the texture from the wall face the ray hit. A closed door has
** its own texture; DOOR_SHUT never reaches here in the mandatory build
** because the parser rejects that character.
*/
int	get_wall_texture_index(t_cub *cub)
{
	if (cub->ray.hit_cell == DOOR_SHUT)
		return (TEX_DOOR);
	if (cub->ray.side == 1)
	{
		if (cub->ray.dir.y > 0)
			return (TEX_SO);
		return (TEX_NO);
	}
	if (cub->ray.dir.x > 0)
		return (TEX_EA);
	return (TEX_WE);
}

/*
** Turns the hit point into a texture column and computes the vertical
** step. It uses the real texture dimensions, so any .xpm size works,
** not just 64x64.
*/
void	setup_texture_math(t_cub *cub)
{
	t_ray	*r;
	t_img	*tex;

	r = &cub->ray;
	tex = &cub->tex[r->tex_idx];
	r->tex_x = (int)(r->wall_x * tex->size.x);
	if (r->side == 0 && r->dir.x > 0)
		r->tex_x = tex->size.x - r->tex_x - 1;
	if (r->side == 1 && r->dir.y < 0)
		r->tex_x = tex->size.x - r->tex_x - 1;
	r->step_tex = (double)tex->size.y / r->line_height;
	r->tex_pos = (r->draw_start - W_HEIGHT / 2 + r->line_height / 2)
		* r->step_tex;
}

/*
** Ceiling and floor are painted column by column, only on the band the
** wall does not cover. Every screen pixel is written exactly once per
** frame, instead of filling the whole screen before drawing.
*/
void	draw_ceiling(t_cub *cub, int x)
{
	int	y;

	y = 0;
	while (y < cub->ray.draw_start)
	{
		my_mlx_pixel_put(&cub->buffer, x, y, cub->map.ceil_color);
		y++;
	}
}

void	draw_floor(t_cub *cub, int x)
{
	int	y;

	y = cub->ray.draw_end + 1;
	while (y < W_HEIGHT)
	{
		my_mlx_pixel_put(&cub->buffer, x, y, cub->map.floor_color);
		y++;
	}
}

/*
** Draws the wall column, darkening the north and south faces to give a
** sense of depth.
*/
void	draw_wall(t_cub *cub, int x)
{
	t_ray	*r;
	int		y;
	int		color;

	r = &cub->ray;
	y = r->draw_start;
	while (y <= r->draw_end)
	{
		color = get_tex_color(&cub->tex[r->tex_idx], r->tex_x,
				(int)r->tex_pos);
		r->tex_pos += r->step_tex;
		if (r->side == 1)
			color = (color >> 1) & 0x7F7F7F;
		my_mlx_pixel_put(&cub->buffer, x, y, color);
		y++;
	}
}
