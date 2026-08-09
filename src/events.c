/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brendos- <brendos-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 13:57:27 by brendos-          #+#    #+#             */
/*   Updated: 2026/08/09 18:00:00 by brendos-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

/*
** KeyPress only switches the key flag on. The movement itself happens
** once per frame, in game_loop. Otherwise the game would depend on the
** X11 keyboard auto-repeat, which waits about half a second before
** repeating and makes diagonal movement impossible.
*/
int	key_press(int key, t_cub *cub)
{
	if (key == KEY_ESC)
		close_game(cub);
	else if (key == KEY_W || key == KEY_UP)
		cub->keys.forward = 1;
	else if (key == KEY_S || key == KEY_DOWN)
		cub->keys.back = 1;
	else if (key == KEY_A)
		cub->keys.left = 1;
	else if (key == KEY_D)
		cub->keys.right = 1;
	else if (key == KEY_LEFT)
		cub->keys.turn_left = 1;
	else if (key == KEY_RIGHT)
		cub->keys.turn_right = 1;
	else if (key == KEY_M)
		cub->minimap_on = !cub->minimap_on;
	else if (key == KEY_E)
		toggle_door(cub);
	return (0);
}

int	key_release(int key, t_cub *cub)
{
	if (key == KEY_W || key == KEY_UP)
		cub->keys.forward = 0;
	else if (key == KEY_S || key == KEY_DOWN)
		cub->keys.back = 0;
	else if (key == KEY_A)
		cub->keys.left = 0;
	else if (key == KEY_D)
		cub->keys.right = 0;
	else if (key == KEY_LEFT)
		cub->keys.turn_left = 0;
	else if (key == KEY_RIGHT)
		cub->keys.turn_right = 0;
	return (0);
}

/*
** MiniLibX does not keep the window contents: once the window is
** covered and exposed again, the X server repaints it black. Redrawing
** on Expose is what keeps the image consistent through minimize and
** restore.
*/
int	on_expose(t_cub *cub)
{
	render_frame(cub);
	return (0);
}

/*
** One frame: apply every key currently held, redraw, and push the
** buffer to the window.
*/
int	game_loop(t_cub *cub)
{
	update_delta_time(cub);
	update_player(cub);
	render_frame(cub);
	return (0);
}

void	setup_events(t_cub *cub)
{
	mlx_hook(cub->win_ptr, EV_KEYPRESS, M_KEYPRESS, key_press, cub);
	mlx_hook(cub->win_ptr, EV_KEYRELEASE, M_KEYRELEASE, key_release, cub);
	mlx_hook(cub->win_ptr, EV_EXPOSE, M_EXPOSE, on_expose, cub);
	mlx_hook(cub->win_ptr, EV_DESTROY, M_DESTROY, close_game, cub);
	mlx_loop_hook(cub->mlx_ptr, game_loop, cub);
	setup_mouse(cub);
}
