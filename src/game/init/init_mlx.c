/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_mlx.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/26 00:45:02 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/10 01:01:34 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * ft_create_window - Create MLX window
 */
static int	ft_create_window(t_data *data)
{
	data->win = mlx_new_window(data->mlx, WINDOW_WIDTH, WINDOW_HEIGHT, "cub3D");
	if (!data->win)
		return (ft_printf_error(ERR_MLX_WINDOW), ERROR);
	return (SUCCESS);
}

/**
 * ft_init_mlx - Initialize MLX library
 */
int	ft_init_mlx(t_data *data)
{
	data->mlx = mlx_init();
	if (!data->mlx)
		return (ft_printf_error(ERR_MLX_INIT), ERROR);
	if (ft_create_window(data) == ERROR)
		return (ERROR);
	return (SUCCESS);
}
