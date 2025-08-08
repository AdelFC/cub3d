/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_map2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 14:42:32 by lde-guil          #+#    #+#             */
/*   Updated: 2025/08/08 18:45:17 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	ft_draw_minimap(t_data *data)
{
	t_map_info	info;
	int			i;
	int			j;

	info.start = ft_get_map_start(data->map);
	ft_get_map_dimensions(data->map, info.start, &info);
	ft_calculate_tile_size(&info);
	i = info.start;
	while (data->map[i])
	{
		j = 0;
		while (data->map[i][j])
		{
			ft_draw_map_tile(data, &info, i, j);
			j++;
		}
		i++;
	}
}

static void	ft_draw_player_direction(t_data *data, t_draw_pos *player,
		int dir_len)
{
	t_draw_pos	start;
	t_draw_pos	end;

	start.x = player->x;
	start.y = player->y;
	start.color = 0xFF0000;
	end.x = player->x + (int)(cos(data->player.angle) * dir_len);
	end.y = player->y + (int)(sin(data->player.angle) * dir_len);
	end.color = 0xFF0000;
	ft_draw_line(data, start, end);
}

void	ft_draw_player(t_data *data)
{
	t_map_info	info;
	t_draw_pos	player;

	info.start = ft_get_map_start(data->map);
	ft_get_map_dimensions(data->map, info.start, &info);
	ft_calculate_tile_size(&info);
	player.size = info.tile_size / 3;
	player.x = (int)(data->player.x * info.tile_size) + info.offset_x - player.size / 2;
	player.y = (int)(data->player.y * info.tile_size) + info.offset_y - player.size / 2;
	player.color = 0xFF0000;
	ft_draw_square(data, player);
	player.x += player.size / 2;
	player.y += player.size / 2;
	ft_draw_player_direction(data, &player, info.tile_size / 2);
}
