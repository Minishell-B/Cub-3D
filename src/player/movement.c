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
