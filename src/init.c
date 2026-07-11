/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brendos- <brendos-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 13:57:33 by brendos-          #+#    #+#             */
/*   Updated: 2026/07/11 13:58:38 by brendos-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

void	init_mlx(t_cub *cub)
{
	// Inicializa o ponteiro raiz da biblioteca
	cub->mlx_ptr = mlx_init();
	if (!cub->mlx_ptr)
	{
		ft_putendl_fd("Error\nFalha ao inicializar a miniLibX.", 2);
		exit(1);
	}

	// Cria a janela usando as macros de resolução
	cub->win_ptr = mlx_new_window(cub->mlx_ptr, W_WIDTH, W_HEIGHT, "cub3D");
	if (!cub->win_ptr)
	{
		ft_putendl_fd("Error\nFalha ao criar a janela.", 2);
		exit(1);
	}

	// Cria a imagem que servirá de buffer
	cub->buffer.img_ptr = mlx_new_image(cub->mlx_ptr, W_WIDTH, W_HEIGHT);
	if (!cub->buffer.img_ptr)
	{
		ft_putendl_fd("Error\nFalha ao criar o buffer de imagem.", 2);
		exit(1);
	}

	// Pega o endereço de memória da imagem para manipulação direta de pixels
	cub->buffer.addr = mlx_get_data_addr(cub->buffer.img_ptr,
			&cub->buffer.bpp,
			&cub->buffer.line_len,
			&cub->buffer.endian);
}

