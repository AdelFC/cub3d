/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 23:36:19 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/10 01:05:17 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * ft_get_map_start - Find start line of map in file
 */
int	ft_get_map_start(char **map)
{
	int	count;
	int	i;

	count = 0;
	i = 0;
	while (map[i] && count < 6)
	{
		if (ft_is_line_empty(map[i]) == ERROR)
			count++;
		i++;
	}
	while (map[i] && ft_is_line_empty(map[i]) == SUCCESS)
		i++;
	return (i);
}

/**
 * ft_get_map_dimensions - Calculate map width and height
 */
void	ft_get_map_dimensions(char **map, int start, t_map_info *info)
{
	int	i;
	int	len;

	info->width = 0;
	info->height = 0;
	i = start;
	while (map[i])
	{
		len = 0;
		while (map[i][len])
			len++;
		if (len > info->width)
			info->width = len;
		info->height++;
		i++;
	}
}

/**
 * ft_calculate_tile_size - Calculate optimal tile size for screen
 */
void	ft_calculate_tile_size(t_map_info *info)
{
	int	tile_w;
	int	tile_h;

	tile_w = WINDOW_WIDTH / info->width;
	tile_h = WINDOW_HEIGHT / info->height;
	info->tile_size = tile_w;
	if (tile_h < tile_w)
		info->tile_size = tile_h;
	info->offset_x = (WINDOW_WIDTH - (info->width * info->tile_size)) / 2;
	info->offset_y = (WINDOW_HEIGHT - (info->height * info->tile_size)) / 2;
}

/**
 * ft_get_tile_color - Get color for map tile type
 */
int	ft_get_tile_color(char tile)
{
	if (tile == '1')
		return (0x202020);
	else if (tile == '0' || tile == 'N' || tile == 'S'
		|| tile == 'E' || tile == 'W')
		return (0xE0E0E0);
	return (0x000000);
}

/**
 * ft_draw_map_tile - Draw single map tile
 */
void	ft_draw_map_tile(t_data *data, t_map_info *info, int i, int j)
{
	t_draw_pos	pos;

	pos.color = ft_get_tile_color(data->map[i][j]);
	if (data->map[i][j] != 32)
	{
		pos.x = j * info->tile_size + info->offset_x;
		pos.y = (i - info->start) * info->tile_size + info->offset_y;
		pos.size = info->tile_size - 1;
		ft_draw_square(data, pos);
	}
}
