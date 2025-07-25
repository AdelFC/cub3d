/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_mlx.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 14:02:53 by afodil-c          #+#    #+#             */
/*   Updated: 2025/07/21 15:19:33 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	ft_load_texture(void *mlx, char *path, t_img *texture)
{
	texture->img = mlx_xpm_file_to_image(mlx, path,
			&texture->width, &texture->height);
	if (!texture->img)
		return (ERROR);
	return (SUCCESS);
}

static int	ft_load_all_textures(t_data *data)
{
	data->textures = malloc(sizeof(t_img) * 4);
	if (!data->textures)
		return (ft_printf_error(ERR_ALLOC), ERROR);
	if (ft_load_texture(data->mlx, data->texture_no, &data->textures[0]) == ERROR)
		return (ft_printf_error(ERR_TEXTURE_NO), ERROR);
	if (ft_load_texture(data->mlx, data->texture_so, &data->textures[1]) == ERROR)
		return (ft_printf_error(ERR_TEXTURE_SO), ERROR);
	if (ft_load_texture(data->mlx, data->texture_we, &data->textures[2]) == ERROR)
		return (ft_printf_error(ERR_TEXTURE_WE), ERROR);
	if (ft_load_texture(data->mlx, data->texture_ea, &data->textures[3]) == ERROR)
		return (ft_printf_error(ERR_TEXTURE_EA), ERROR);
	return (SUCCESS);
}

static int	ft_create_window(t_data *data)
{
	data->win = mlx_new_window(data->mlx, WIN_WIDTH, WIN_HEIGHT, "cub3D");
	if (!data->win)
		return (ft_printf_error(ERR_MLX_WINDOW), ERROR);
	return (SUCCESS);
}

static int	ft_create_image(t_data *data)
{
	data->img = malloc(sizeof(t_img));
	if (!data->img)
		return (ft_printf_error(ERR_ALLOC), ERROR);
	data->img->img = mlx_new_image(data->mlx, WIN_WIDTH, WIN_HEIGHT);
	if (!data->img->img)
		return (ft_printf_error(ERR_MLX_IMAGE), ERROR);
	return (SUCCESS);
}

int	ft_init_mlx(t_data *data)
{
	data->mlx = mlx_init();
	if (!data->mlx)
		return (ft_printf_error(ERR_MLX_INIT), ERROR);
	if (ft_create_window(data) == ERROR)
		return (ERROR);
	if (ft_load_all_textures(data) == ERROR)
		return (ERROR);
	if (ft_create_image(data) == ERROR)
		return (ERROR);
	return (SUCCESS);
}