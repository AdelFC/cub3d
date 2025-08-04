/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 14:42:14 by lde-guil          #+#    #+#             */
/*   Updated: 2025/07/29 01:26:07 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	ft_can_move(t_data *data, double new_x, double new_y)
{
	int			grid_x;
	int			grid_y;
	int			map_start;
	t_map_info	info;
	double		margin;

	margin = 0.2;
	map_start = ft_get_map_start(data->map);
	ft_get_map_dimensions(data->map, map_start, &info);
	grid_x = (int)(new_x);
	grid_y = (int)(new_y);
	if (grid_x < 0 || grid_y < 0 || grid_x >= info.width || grid_y >= info.height)
		return (ERROR);
	if (data->map[map_start + grid_y][grid_x] == '1')
		return (ERROR);
	if (data->map[map_start + (int)(new_y - margin)][grid_x] == '1')
		return (ERROR);
	if (data->map[map_start + (int)(new_y + margin)][grid_x] == '1')
		return (ERROR);
	if (data->map[map_start + grid_y][(int)(new_x - margin)] == '1')
		return (ERROR);
	if (data->map[map_start + grid_y][(int)(new_x + margin)] == '1')
		return (ERROR);
	return (SUCCESS);
}

void	move_player(t_player *player, t_data *data)
{
	double	speed;
	double	cos_angle;
	double	sin_angle;
	double	new_x;
	double	new_y;

	speed = 0.1;
	cos_angle = cos(player->angle);
	sin_angle = sin(player->angle);
	if (player->key_up)
	{
		new_x = player->x + cos_angle * speed;
		new_y = player->y + sin_angle * speed;
		if (ft_can_move(data, new_x, new_y) == SUCCESS)
		{
			player->x = new_x;
			player->y = new_y;
		}
	}
	if (player->key_down)
	{
		new_x = player->x - cos_angle * speed;
		new_y = player->y - sin_angle * speed;
		if (ft_can_move(data, new_x, new_y) == SUCCESS)
		{
			player->x = new_x;
			player->y = new_y;
		}
	}
	if (player->key_left)
	{
		new_x = player->x + sin_angle * speed;
		new_y = player->y - cos_angle * speed;
		if (ft_can_move(data, new_x, new_y) == SUCCESS)
		{
			player->x = new_x;
			player->y = new_y;
		}
	}
	if (player->key_right)
	{
		new_x = player->x - sin_angle * speed;
		new_y = player->y + cos_angle * speed;
		if (ft_can_move(data, new_x, new_y) == SUCCESS)
		{
			player->x = new_x;
			player->y = new_y;
		}
	}
	rotate_player(player);
}

void	rotate_player(t_player *player)
{
	double	rotation_speed;

	rotation_speed = 0.05;
	if (player->right_rotate)
		player->angle += rotation_speed;
	if (player->left_rotate)
		player->angle -= rotation_speed;
	if (player->angle > 2 * PI)
		player->angle = 0;
	if (player->angle < 0)
		player->angle = 2 * PI;
}
