/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brendos- <brendos-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 13:25:21 by brendos-          #+#    #+#             */
/*   Updated: 2026/07/11 14:20:28 by brendos-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"


int	main(int argc, char **argv)
{
	t_cub	cub;

	if (argc != 2)
	{
		ft_putendl_fd("Error\nUso correto: ./cub3D <arquivo_do_mapa.cub>", 2);
		return (1);
	}
    (void)argv;
    
	ft_bzero(&cub, sizeof(t_cub));

	// Injeta os dados fictícios na struct parse provissório
	init_mock_data(&cub);

	init_mlx(&cub);
	render_background(&cub);
	setup_events(&cub);

	mlx_loop(cub.mlx_ptr);

	return (0);
}
