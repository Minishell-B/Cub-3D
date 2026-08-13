/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brendos- <brendos-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 13:25:08 by brendos-          #+#    #+#             */
/*   Updated: 2026/08/09 18:00:00 by brendos-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

void	load_one_texture(t_cub *cub, int id, char *path)
{
	t_img	*tex;

	if (!path)
		exit_error(cub, "missing texture path", NULL);
	tex = &cub->tex[id];
	tex->img_ptr = mlx_xpm_file_to_image(cub->mlx_ptr, path,
			&tex->size.x, &tex->size.y);
	if (!tex->img_ptr)
		exit_error(cub, "could not load texture", path);
	tex->addr = mlx_get_data_addr(tex->img_ptr, &tex->bpp,
			&tex->line_len, &tex->endian);
}

void	load_textures(t_cub *cub)
{
	load_one_texture(cub, TEX_NO, cub->map.no_path);
	load_one_texture(cub, TEX_SO, cub->map.so_path);
	load_one_texture(cub, TEX_WE, cub->map.we_path);
	load_one_texture(cub, TEX_EA, cub->map.ea_path);
	load_door_texture(cub);
}

int	get_tex_color(t_img *tex, int x, int y)
{
	char	*dst;

	if (x < 0)
		x = 0;
	if (y < 0)
		y = 0;
	if (x >= tex->size.x)
		x = tex->size.x - 1;
	if (y >= tex->size.y)
		y = tex->size.y - 1;
	dst = tex->addr + (y * tex->line_len + x * (tex->bpp / 8));
	return (*(unsigned int *)dst);
}
