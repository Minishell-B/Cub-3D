/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brendos- <brendos-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 13:57:33 by brendos-          #+#    #+#             */
/*   Updated: 2026/08/09 18:00:00 by brendos-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

/*
** MiniLibX root pointer and window. On failure exit_error frees
** whatever already exists before quitting.
*/
void	init_window(t_cub *cub)
{
	cub->mlx_ptr = mlx_init();
	if (!cub->mlx_ptr)
		exit_error(cub, "could not initialise MiniLibX", NULL);
	cub->win_ptr = mlx_new_window(cub->mlx_ptr, W_WIDTH, W_HEIGHT, "cub3D");
	if (!cub->win_ptr)
		exit_error(cub, "could not create the window", NULL);
}

/*
** The image used as a back buffer. size is filled in here because
** my_mlx_pixel_put relies on those bounds to never write outside.
*/
void	init_buffer(t_cub *cub)
{
	cub->buffer.size.x = W_WIDTH;
	cub->buffer.size.y = W_HEIGHT;
	cub->buffer.img_ptr = mlx_new_image(cub->mlx_ptr, W_WIDTH, W_HEIGHT);
	if (!cub->buffer.img_ptr)
		exit_error(cub, "could not create the image buffer", NULL);
	cub->buffer.addr = mlx_get_data_addr(cub->buffer.img_ptr,
			&cub->buffer.bpp, &cub->buffer.line_len, &cub->buffer.endian);
}

void	init_mlx(t_cub *cub)
{
	init_window(cub);
	init_buffer(cub);
	cub->minimap_on = 1;
}
