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
