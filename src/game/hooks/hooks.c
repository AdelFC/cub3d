/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 15:58:57 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/10 00:58:37 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * ft_handle_keypress - Handle key press events
 */
int	ft_handle_keypress(int keycode, t_data *data)
{
	if (keycode == KEY_ESC)
		ft_close_game(data);
	else if (keycode == KEY_W)
		data->player.key_up = 1;
	else if (keycode == KEY_S)
		data->player.key_down = 1;
	else if (keycode == KEY_A)
		data->player.key_left = 1;
	else if (keycode == KEY_D)
		data->player.key_right = 1;
	else if (keycode == KEY_LEFT)
		data->player.left_rotate = 1;
	else if (keycode == KEY_RIGHT)
		data->player.right_rotate = 1;
	return (SUCCESS);
}

/**
 * ft_handle_keyrelease - Handle key release events
 */
int	ft_handle_keyrelease(int keycode, t_data *data)
{
	if (keycode == KEY_W)
		data->player.key_up = 0;
	else if (keycode == KEY_S)
		data->player.key_down = 0;
	else if (keycode == KEY_A)
		data->player.key_left = 0;
	else if (keycode == KEY_D)
		data->player.key_right = 0;
	else if (keycode == KEY_LEFT)
		data->player.left_rotate = 0;
	else if (keycode == KEY_RIGHT)
		data->player.right_rotate = 0;
	return (SUCCESS);
}

/**
 * ft_close_game - Handle game exit
 */
int	ft_close_game(t_data *data)
{
	ft_clean_exit(data);
	exit(EXIT_SUCCESS);
	return (SUCCESS);
}

/**
 * ft_setup_hooks - Initialize MLX event hooks
 */
void	ft_setup_hooks(t_data *data)
{
	mlx_hook(data->win, 2, 1L << 0, &ft_handle_keypress, data);
	mlx_hook(data->win, 3, 1L << 1, &ft_handle_keyrelease, data);
	mlx_hook(data->win, 17, 0, &ft_close_game, data);
	mlx_loop_hook(data->mlx, &ft_render_frame, data);
}
