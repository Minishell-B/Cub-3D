/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brendos- <brendos-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 14:00:06 by brendos-          #+#    #+#             */
/*   Updated: 2026/08/09 18:00:00 by brendos-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

/*
** Writes the colour straight into the right byte of the image. The
** bound check turns any drawing outside the screen into a no-op
** instead of corrupting memory.
*/
void	my_mlx_pixel_put(t_img *img, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || y < 0 || x >= img->size.x || y >= img->size.y)
		return ;
	dst = img->addr + (y * img->line_len + x * (img->bpp / 8));
	*(unsigned int *)dst = color;
}

/*
** Measures how long the previous frame took and turns the per second
** speeds into the step to apply on this frame. Everything downstream
** keeps reading player.move_speed and player.rot_speed as a plain per
** frame step, so no other function needs to know about timing.
*/
void	update_delta_time(t_cub *cub)
{
	struct timeval	tv;
	long			now;
	double			delta;

	gettimeofday(&tv, NULL);
	now = tv.tv_sec * 1000000L + tv.tv_usec;
	if (cub->last_time == 0)
		cub->last_time = now;
	delta = (now - cub->last_time) / 1000000.0;
	cub->last_time = now;
	if (delta > MAX_DELTA)
		delta = MAX_DELTA;
	cub->player.move_speed = MOVE_SPEED * delta;
	cub->player.rot_speed = ROT_SPEED * delta;
}

/*
** A whole frame. mlx_put_image_to_window is the last statement and the
** only one in the project: everything that has to be drawn is already
** in the buffer by the time the image reaches the window.
*/
void	render_frame(t_cub *cub)
{
	raycast_engine(cub);
	draw_minimap(cub);
	mlx_put_image_to_window(cub->mlx_ptr, cub->win_ptr,
		cub->buffer.img_ptr, 0, 0);
}
