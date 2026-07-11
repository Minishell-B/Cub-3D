/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brendos- <brendos-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 13:57:27 by brendos-          #+#    #+#             */
/*   Updated: 2026/07/11 13:57:28 by brendos-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

/*
** Destrói as instâncias da minilibX e encerra o programa com sucesso.
*/
int	close_game(t_cub *cub)
{
	mlx_destroy_image(cub->mlx_ptr, cub->buffer.img_ptr);
	mlx_destroy_window(cub->mlx_ptr, cub->win_ptr);
	exit(0);
	return (0);
}

/*
** Verifica se a tecla pressionada foi o ESC.
** 65307 é o código do ESC no Linux (X11) e 53 no macOS.
*/
int	key_press(int keycode, t_cub *cub)
{
	if (keycode == 65307 || keycode == 53)
		close_game(cub);
	return (0);
}

/*
** Mapeia os eventos nativos da janela para as funções acima.
*/
void	setup_events(t_cub *cub)
{
	// 2 é o evento de KeyPress.
	mlx_hook(cub->win_ptr, 2, 1L << 0, key_press, cub);
	
	// 17 é o evento DestroyNotify (clicar no X da janela).
	mlx_hook(cub->win_ptr, 17, 1L << 17, close_game, cub);
}