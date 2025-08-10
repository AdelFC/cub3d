/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 15:57:09 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/10 02:14:17 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	ft_has_player_moved(t_data *data)
{
	static double	last_x = -1;
	static double	last_y = -1;
	static double	last_angle = -1;

	if (last_x != data->player.x || last_y != data->player.y
		|| last_angle != data->player.angle)
	{
		last_x = data->player.x;
		last_y = data->player.y;
		last_angle = data->player.angle;
		return (1);
	}
	return (0);
}

/**
 * ft_render_frame - Main rendering loop function
 *
 * Handles player movement, renders 3D view and minimap when needed
 */
int	ft_render_frame(t_data *data)
{
	move_player(&data->player, data);
	if (ft_has_player_moved(data))
	{
		ft_render_3d_view(data);
		ft_draw_minimap(data);
		ft_draw_player(data);
		mlx_put_image_to_window(data->mlx, data->win, data->img->img, 0, 0);
	}
	return (SUCCESS);
}
