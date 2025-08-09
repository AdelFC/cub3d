/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 18:32:49 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/10 01:08:12 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * check_wall_collision - Check if position is blocked by wall
 */
static int	check_wall_collision(t_data *data, double x, double y)
{
	int			map_start;
	t_map_info	info;

	map_start = ft_get_map_start(data->map);
	ft_get_map_dimensions(data->map, map_start, &info);
	if ((int)x < 0 || (int)y < 0 || (int)x >= info.width
		|| (int)y >= info.height)
		return (ERROR);
	if (data->map[map_start + (int)y][(int)x] == '1')
		return (ERROR);
	return (SUCCESS);
}

/**
 * ft_can_move - Check if movement to position is valid
 */
static int	ft_can_move(t_data *data, double new_x, double new_y)
{
	double	margin;

	margin = COLLISION_MARGIN;
	if (check_wall_collision(data, new_x, new_y) == ERROR)
		return (ERROR);
	if (check_wall_collision(data, new_x - margin, new_y) == ERROR)
		return (ERROR);
	if (check_wall_collision(data, new_x + margin, new_y) == ERROR)
		return (ERROR);
	if (check_wall_collision(data, new_x, new_y - margin) == ERROR)
		return (ERROR);
	if (check_wall_collision(data, new_x, new_y + margin) == ERROR)
		return (ERROR);
	return (SUCCESS);
}

/**
 * move_forward_backward - Handle W/S key movement
 */
static void	move_forward_backward(t_player *player, t_data *data, double speed)
{
	double	new_x;
	double	new_y;

	if (player->key_up)
	{
		new_x = player->x + cos(player->angle) * speed;
		new_y = player->y + sin(player->angle) * speed;
		if (ft_can_move(data, new_x, new_y) == SUCCESS)
		{
			player->x = new_x;
			player->y = new_y;
		}
	}
	if (player->key_down)
	{
		new_x = player->x - cos(player->angle) * speed;
		new_y = player->y - sin(player->angle) * speed;
		if (ft_can_move(data, new_x, new_y) == SUCCESS)
		{
			player->x = new_x;
			player->y = new_y;
		}
	}
}

/**
 * move_strafe - Handle A/D key movement
 */
static void	move_strafe(t_player *player, t_data *data, double speed)
{
	double	new_x;
	double	new_y;

	if (player->key_left)
	{
		new_x = player->x + sin(player->angle) * speed;
		new_y = player->y - cos(player->angle) * speed;
		if (ft_can_move(data, new_x, new_y) == SUCCESS)
		{
			player->x = new_x;
			player->y = new_y;
		}
	}
	if (player->key_right)
	{
		new_x = player->x - sin(player->angle) * speed;
		new_y = player->y + cos(player->angle) * speed;
		if (ft_can_move(data, new_x, new_y) == SUCCESS)
		{
			player->x = new_x;
			player->y = new_y;
		}
	}
}

/**
 * move_player - Main movement handler
 */
void	move_player(t_player *player, t_data *data)
{
	double	speed;

	speed = PLAYER_SPEED;
	move_forward_backward(player, data, speed);
	move_strafe(player, data, speed);
	rotate_player(player);
}
