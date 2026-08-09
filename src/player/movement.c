/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brendos- <brendos-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 13:25:08 by brendos-          #+#    #+#             */
/*   Updated: 2026/08/09 18:00:00 by brendos-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

/*
** A cell is walkable only if it is floor, a spawn marker or an open
** door. Space, wall, closed door and anything outside the grid block
** the player. The bound checks come before indexing the array,
** otherwise a map with a hole would lead to a segfault.
*/
int	is_walkable(t_cub *cub, double x, double y)
{
	char	cell;

	if (x < 0 || y < 0)
		return (0);
	if ((int)y >= cub->map.size.y || (int)x >= cub->map.size.x)
		return (0);
	cell = cub->map.grid[(int)y][(int)x];
	if (cell == CELL_FLOOR || cell == DOOR_OPEN)
		return (1);
	if (cell == 'N' || cell == 'S' || cell == 'E' || cell == 'W')
		return (1);
	return (0);
}

/*
** The player is not a point: this checks the four corners of a box of
** side 2 * COLL_MARGIN around the target. Without it the camera slides
** into the wall and the texture stretches over the whole screen.
*/
int	can_move(t_cub *cub, double x, double y)
{
	if (!is_walkable(cub, x + COLL_MARGIN, y + COLL_MARGIN))
		return (0);
	if (!is_walkable(cub, x - COLL_MARGIN, y + COLL_MARGIN))
		return (0);
	if (!is_walkable(cub, x + COLL_MARGIN, y - COLL_MARGIN))
		return (0);
	if (!is_walkable(cub, x - COLL_MARGIN, y - COLL_MARGIN))
		return (0);
	return (1);
}

/*
** Walks forward (dir = 1) or backward (dir = -1). Each axis is tested
** separately so the player can slide along a wall instead of sticking
** to it.
*/
void	move_player(t_cub *cub, int dir)
{
	t_player	*p;
	double		next_x;
	double		next_y;

	p = &cub->player;
	next_x = p->pos.x + p->dir.x * p->move_speed * dir;
	next_y = p->pos.y + p->dir.y * p->move_speed * dir;
	if (can_move(cub, next_x, p->pos.y))
		p->pos.x = next_x;
	if (can_move(cub, p->pos.x, next_y))
		p->pos.y = next_y;
}

/*
** Side step: right (dir = 1) or left (dir = -1). It uses the vector
** perpendicular to dir, whose length is 1. Using plane instead would
** make side stepping 34% slower, since plane is 0.66 long (the FOV).
*/
void	strafe_player(t_cub *cub, int dir)
{
	t_player	*p;
	double		next_x;
	double		next_y;

	p = &cub->player;
	next_x = p->pos.x - p->dir.y * p->move_speed * dir;
	next_y = p->pos.y + p->dir.x * p->move_speed * dir;
	if (can_move(cub, next_x, p->pos.y))
		p->pos.x = next_x;
	if (can_move(cub, p->pos.x, next_y))
		p->pos.y = next_y;
}

/*
** Applies every key currently held, once per frame. Two of them at the
** same time work, so diagonal movement is possible.
*/
void	update_player(t_cub *cub)
{
	if (cub->keys.forward)
		move_player(cub, 1);
	if (cub->keys.back)
		move_player(cub, -1);
	if (cub->keys.left)
		strafe_player(cub, -1);
	if (cub->keys.right)
		strafe_player(cub, 1);
	if (cub->keys.turn_left)
		rotate_camera(cub, -cub->player.rot_speed);
	if (cub->keys.turn_right)
		rotate_camera(cub, cub->player.rot_speed);
}
