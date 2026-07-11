/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brendos- <brendos-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 14:00:06 by brendos-          #+#    #+#             */
/*   Updated: 2026/07/11 14:26:50 by brendos-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

/*
** Injeta a cor diretamente no byte correto da memória da imagem.
*/
void	my_mlx_pixel_put(t_img *img, int x, int y, int color)
{
	char	*dst;

	dst = img->addr + (y * img->line_len + x * (img->bpp / 8));
	*(unsigned int *)dst = color;
}

/*
** Pinta a metade superior com a cor do teto e a inferior com a do chão.
*/
void	render_background(t_cub *cub)
{
	int	x;
	int	y;

	y = 0;
	while (y < W_HEIGHT)
	{
		x = 0;
		while (x < W_WIDTH)
		{
			// Se o Y for menor que a metade da tela, pinta o teto
			if (y < W_HEIGHT / 2)
				my_mlx_pixel_put(&cub->buffer, x, y, cub->map.ceil_color);
			// Caso contrário, pinta o chão
			else
				my_mlx_pixel_put(&cub->buffer, x, y, cub->map.floor_color);
			x++;
		}
		y++;
	}
	// Empurra a imagem completa da memória para a janela de uma só vez
	mlx_put_image_to_window(cub->mlx_ptr, cub->win_ptr, cub->buffer.img_ptr, 0, 0);
}