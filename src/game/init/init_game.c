/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_game.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/26 00:45:12 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/10 01:00:48 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * ft_load_texture - Load texture from XPM file
 */
static int	ft_load_texture(void *mlx, char *path, t_img *texture)
{
	texture->img = mlx_xpm_file_to_image(mlx, path,
			&texture->width, &texture->height);
	if (!texture->img)
		return (ERROR);
	texture->addr = mlx_get_data_addr(texture->img, &texture->bpp,
			&texture->line_len, &texture->endian);
	return (SUCCESS);
}

/**
 * ft_load_all_textures - Load all wall textures
 */
static int	ft_load_all_textures(t_data *data)
{
	if (ft_load_texture(data->mlx, data->texture_no,
			&data->texture_north) == ERROR)
		return (ft_printf_error(ERR_TEXTURE_NO), ERROR);
	if (ft_load_texture(data->mlx, data->texture_so,
			&data->texture_south) == ERROR)
		return (ft_printf_error(ERR_TEXTURE_SO), ERROR);
	if (ft_load_texture(data->mlx, data->texture_we,
			&data->texture_west) == ERROR)
		return (ft_printf_error(ERR_TEXTURE_WE), ERROR);
	if (ft_load_texture(data->mlx, data->texture_ea,
			&data->texture_east) == ERROR)
		return (ft_printf_error(ERR_TEXTURE_EA), ERROR);
	return (SUCCESS);
}

/**
 * ft_create_image - Create main rendering image buffer
 */
static int	ft_create_image(t_data *data)
{
	data->img = malloc(sizeof(t_img));
	if (!data->img)
		return (ft_printf_error(ERR_ALLOC), ERROR);
	data->img->img = mlx_new_image(data->mlx, WINDOW_WIDTH, WINDOW_HEIGHT);
	if (!data->img->img)
		return (ft_printf_error(ERR_MLX_IMAGE), ERROR);
	data->img->addr = mlx_get_data_addr(data->img->img, &data->img->bpp,
			&data->img->line_len, &data->img->endian);
	data->img->width = WINDOW_WIDTH;
	data->img->height = WINDOW_HEIGHT;
	return (SUCCESS);
}

/**
 * ft_init_game - Initialize game resources
 *
 * Loads all textures and creates the main rendering image buffer
 */
int	ft_init_game(t_data *data)
{
	if (ft_load_all_textures(data) == ERROR)
		return (ERROR);
	if (ft_create_image(data) == ERROR)
		return (ERROR);
	return (SUCCESS);
}
