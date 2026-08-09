/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brendos- <brendos-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 13:25:08 by brendos-          #+#    #+#             */
/*   Updated: 2026/08/09 18:00:00 by brendos-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

/*
** Releases everything owned by the map struct: the grid itself and the
** texture paths. Safe to call on a zeroed struct.
*/
void	free_map_grid(t_cub *cub)
{
	int	i;

	if (cub->map.grid)
	{
		i = 0;
		while (cub->map.grid[i])
		{
			free(cub->map.grid[i]);
			i++;
		}
		free(cub->map.grid);
		cub->map.grid = NULL;
	}
	free(cub->map.no_path);
	free(cub->map.so_path);
	free(cub->map.we_path);
	free(cub->map.ea_path);
	cub->map.no_path = NULL;
	cub->map.so_path = NULL;
	cub->map.we_path = NULL;
	cub->map.ea_path = NULL;
}

/*
** Destroys the loaded textures. Each slot is checked on its own because
** the array may be half filled if load_textures fails midway.
*/
void	destroy_textures(t_cub *cub)
{
	int	i;

	i = 0;
	while (i < TEX_COUNT)
	{
		if (cub->tex[i].img_ptr)
		{
			mlx_destroy_image(cub->mlx_ptr, cub->tex[i].img_ptr);
			cub->tex[i].img_ptr = NULL;
		}
		i++;
	}
}

/*
** Master cleanup. Destroys the images, closes the window and frees the
** MiniLibX display, which is required on Linux/X11. Without mlx_ptr
** there is nothing from MiniLibX to destroy.
*/
void	free_all(t_cub *cub)
{
	free_map_grid(cub);
	free_str_array(cub->tmp_lines);
	free_str_array(cub->tmp_split);
	cub->tmp_lines = NULL;
	cub->tmp_split = NULL;
	if (!cub->mlx_ptr)
		return ;
	destroy_textures(cub);
	if (cub->buffer.img_ptr)
		mlx_destroy_image(cub->mlx_ptr, cub->buffer.img_ptr);
	if (cub->win_ptr)
		mlx_destroy_window(cub->mlx_ptr, cub->win_ptr);
	cub->buffer.img_ptr = NULL;
	cub->win_ptr = NULL;
	mlx_destroy_display(cub->mlx_ptr);
	free(cub->mlx_ptr);
	cub->mlx_ptr = NULL;
}

/*
** Clean exit through ESC or the window close button.
*/
int	close_game(t_cub *cub)
{
	free_all(cub);
	exit(EXIT_SUCCESS);
	return (0);
}

/*
** Single error exit, in the format required by the subject: "Error\n"
** followed by an explicit message, both on stderr. Frees everything
** before quitting. The detail argument is optional and may be NULL.
*/
void	exit_error(t_cub *cub, char *msg, char *detail)
{
	ft_putstr_fd("Error\n", 2);
	ft_putstr_fd(msg, 2);
	if (detail)
	{
		ft_putstr_fd(": ", 2);
		ft_putstr_fd(detail, 2);
	}
	ft_putstr_fd("\n", 2);
	if (cub)
		free_all(cub);
	exit(EXIT_FAILURE);
}
