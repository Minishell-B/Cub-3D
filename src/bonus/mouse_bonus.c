/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brendos- <brendos-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 18:00:00 by brendos-          #+#    #+#             */
/*   Updated: 2026/08/09 18:00:00 by brendos-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

/*
** Rotates by how far the pointer moved since the previous event, not
** by its distance to the centre of the window. That distinction
** matters: mlx_mouse_move is asynchronous, so several motion events
** can arrive before the pointer is actually back at the centre, and
** measuring from the centre would apply that same large offset once
** per event, turning one flick into a full spin.
** The pointer is only warped back when it gets close to a border,
** which keeps the turning endless while making the warp rare enough
** not to interfere. MOUSE_MAX_STEP caps a single jump, so a sudden
** move or a warp still in flight cannot spin the camera.
*/
static int	on_mouse_move(int x, int y, t_cub *cub)
{
	int	delta;

	(void)y;
	delta = x - cub->mouse_x;
	cub->mouse_x = x;
	if (delta > MOUSE_MAX_STEP)
		delta = MOUSE_MAX_STEP;
	if (delta < -MOUSE_MAX_STEP)
		delta = -MOUSE_MAX_STEP;
	if (delta != 0)
		rotate_camera(cub, delta * MOUSE_SENS);
	if (x < MOUSE_EDGE || x > W_WIDTH - MOUSE_EDGE)
	{
		cub->mouse_x = W_WIDTH / 2;
		mlx_mouse_move(cub->mlx_ptr, cub->win_ptr, W_WIDTH / 2, W_HEIGHT / 2);
	}
	return (0);
}

void	setup_mouse(t_cub *cub)
{
	cub->mouse_x = W_WIDTH / 2;
	mlx_mouse_hide(cub->mlx_ptr, cub->win_ptr);
	mlx_mouse_move(cub->mlx_ptr, cub->win_ptr, W_WIDTH / 2, W_HEIGHT / 2);
	mlx_hook(cub->win_ptr, EV_MOUSEMOVE, M_MOUSEMOVE, on_mouse_move, cub);
}
