/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: chagas <chagas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 13:25:21 by brendos-          #+#    #+#             */
/*   Updated: 2026/08/14 03:02:21 by chagas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

int	main(int argc, char **argv)
{
	t_cub	cub;

	if (argc != 2)
	{
		ft_putstr_fd("Error\n", 2);
		ft_putendl_fd("usage: ./cub3D <scene.cub>", 2);
		return (EXIT_FAILURE);
	}
	ft_bzero(&cub, sizeof(t_cub));
	parse_scene(&cub, argv[1]);
	init_mlx(&cub);
	load_textures(&cub);
	setup_events(&cub);
	render_frame(&cub);
	mlx_loop(cub.mlx_ptr);
	return (0);
}
