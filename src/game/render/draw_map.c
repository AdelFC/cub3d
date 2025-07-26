/* ************************************************************************** */
/**/
/*:::  ::::::::   */
/*   draw_map.c :+:  :+::+:   */
/*+:+ +:+ +:+ */
/*   By: afodil-c <afodil-c@student.42.fr>  +#+  +:+   +#+*/
/*+#+#+#+#+#+   +#+   */
/*   Created: 2025/07/26 00:52:00 by afodil-c  #+##+# */
/*   Updated: 2025/07/26 15:56:56 by afodil-c ###   ########.fr   */
/**/
/* ************************************************************************** */

#include "cub3d.h"

static int	ft_get_map_start(char **map)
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

static void	ft_get_map_dimensions(char **map, int start, t_map_info *info)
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

static void	ft_calculate_tile_size(t_map_info *info)
{
	int	tile_w;
	int	tile_h;

	tile_w = WIN_WIDTH / info->width;
	tile_h = WIN_HEIGHT / info->height;
	info->tile_size = tile_w;
	if (tile_h < tile_w)
		info->tile_size = tile_h;
	info->offset_x = (WIN_WIDTH - (info->width * info->tile_size)) / 2;
	info->offset_y = (WIN_HEIGHT - (info->height * info->tile_size)) / 2;
}

static int	ft_get_tile_color(char tile)
{
	if (tile == '1')
		return (0x202020);
	else if (tile == '0' || tile == 'N' || tile == 'S'
		|| tile == 'E' || tile == 'W')
		return (0xE0E0E0);
	return (0x000000);
}

static void	ft_draw_map_tile(t_data *data, t_map_info *info, int i, int j)
{
	t_draw_pos	pos;

	pos.color = ft_get_tile_color(data->map[i][j]);
	if (data->map[i][j] != 32)
	{
		pos.x = j * info->tile_size + info->offset_x;
		pos.y = (i - info->start) * info->tile_size + info->offset_y;
		pos.size = info->tile_size - 1;
		ft_draw_square(data, pos.x, pos.y, pos.size, pos.color);
	}
}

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

static void	ft_draw_player_direction(t_data *data, t_draw_pos *player, int dir_len)
{
	int	end_x;
	int	end_y;

	end_x = player->x + (int)(cos(data->player.angle) * dir_len);
	end_y = player->y + (int)(sin(data->player.angle) * dir_len);
	ft_draw_line(data, player->x, player->y, end_x, end_y, 0xFF0000);
}

void	ft_draw_player(t_data *data)
{
	t_map_info	info;
	t_draw_pos	player;

	info.start = ft_get_map_start(data->map);
	ft_get_map_dimensions(data->map, info.start, &info);
	ft_calculate_tile_size(&info);
	player.size = info.tile_size / 3;
	player.x = (int)(data->player.x * info.tile_size) + info.offset_x;
	player.y = (int)(data->player.y * info.tile_size) + info.offset_y;
	player.color = 0xFF0000;
	ft_draw_square(data, player.x - player.size / 2,
		player.y - player.size / 2, player.size, player.color);
	ft_draw_player_direction(data, &player, info.tile_size / 2);
}
