/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 15:59:36 by afodil-c          #+#    #+#             */
/*   Updated: 2025/07/26 17:18:54 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	ft_free_textures_paths(t_data *data)
{
	if (data->texture_no)
		free(data->texture_no);
	if (data->texture_so)
		free(data->texture_so);
	if (data->texture_we)
		free(data->texture_we);
	if (data->texture_ea)
		free(data->texture_ea);
}

static void	ft_free_map(t_data *data)
{
	int	i;

	if (!data->map)
		return ;
	i = 0;
	while (data->map[i])
	{
		free(data->map[i]);
		i++;
	}
	free(data->map);
}

static void	ft_destroy_textures(t_data *data)
{
	if (!data->mlx)
		return ;
	if (data->texture_north.img)
		mlx_destroy_image(data->mlx, data->texture_north.img);
	if (data->texture_south.img)
		mlx_destroy_image(data->mlx, data->texture_south.img);
	if (data->texture_west.img)
		mlx_destroy_image(data->mlx, data->texture_west.img);
	if (data->texture_east.img)
		mlx_destroy_image(data->mlx, data->texture_east.img);
}

static void	ft_destroy_mlx(t_data *data)
{
	if (data->img)
	{
		if (data->img->img && data->mlx)
			mlx_destroy_image(data->mlx, data->img->img);
		free(data->img);
	}
	if (data->win && data->mlx)
		mlx_destroy_window(data->mlx, data->win);
	if (data->mlx)
	{
		mlx_destroy_display(data->mlx);
		free(data->mlx);
	}
}

void	ft_clean_exit(t_data *data)
{
	ft_free_textures_paths(data);
	ft_free_map(data);
	ft_destroy_textures(data);
	ft_destroy_mlx(data);
}
