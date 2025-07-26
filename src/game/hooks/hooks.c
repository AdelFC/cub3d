/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 15:58:57 by afodil-c          #+#    #+#             */
/*   Updated: 2025/07/26 01:00:14 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	ft_handle_keypress(int keycode, t_data *data)
{
	if (keycode == ESC)
		ft_close_game(data);
	else if (keycode == W)
		data->player.key_up = 1;
	else if (keycode == S)
		data->player.key_down = 1;
	else if (keycode == A)
		data->player.key_left = 1;
	else if (keycode == D)
		data->player.key_right = 1;
	else if (keycode == LEFT)
		data->player.left_rotate = 1;
	else if (keycode == RIGHT)
		data->player.right_rotate = 1;
	return (SUCCESS);
}

int	ft_handle_keyrelease(int keycode, t_data *data)
{
	if (keycode == W)
		data->player.key_up = 0;
	else if (keycode == S)
		data->player.key_down = 0;
	else if (keycode == A)
		data->player.key_left = 0;
	else if (keycode == D)
		data->player.key_right = 0;
	else if (keycode == LEFT)
		data->player.left_rotate = 0;
	else if (keycode == RIGHT)
		data->player.right_rotate = 0;
	return (SUCCESS);
}

int	ft_close_game(t_data *data)
{
	ft_clean_exit(data);
	exit(EXIT_SUCCESS);
	return (SUCCESS);
}

void	ft_setup_hooks(t_data *data)
{
	mlx_hook(data->win, 2, 1L << 0, &ft_handle_keypress, data);
	mlx_hook(data->win, 3, 1L << 1, &ft_handle_keyrelease, data);
	mlx_hook(data->win, 17, 0, &ft_close_game, data);
	mlx_loop_hook(data->mlx, &ft_render_frame, data);
}
