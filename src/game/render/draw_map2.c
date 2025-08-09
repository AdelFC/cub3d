/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_map2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 14:42:32 by lde-guil          #+#    #+#             */
/*   Updated: 2025/08/09 00:31:16 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	ft_draw_minimap_background(t_data *data, int size, int margin)
{
	int	x;
	int	y;
	int	color;

	color = 0x1A1A1A;
	y = 0;
	while (y < size)
	{
		x = 0;
		while (x < size)
		{
			ft_put_pixel(data, margin + x, margin + y, color);
			x++;
		}
		y++;
	}
}

static void	ft_draw_minimap_border(t_data *data, int size, int margin)
{
	t_draw_pos	pos;
	int			i;
	int			j;

	ft_draw_minimap_background(data, size, margin);
	pos.color = 0x606060;
	i = 0;
	while (i < 2)
	{
		j = 0;
		while (j < size)
		{
			ft_put_pixel(data, margin + j, margin + i, pos.color);
			ft_put_pixel(data, margin + j, margin + size - 1 - i, pos.color);
			ft_put_pixel(data, margin + i, margin + j, pos.color);
			ft_put_pixel(data, margin + size - 1 - i, margin + j, pos.color);
			j++;
		}
		i++;
	}
}

static void	ft_draw_minimap_tile(t_data *data, int x, int y, int color)
{
	int	tile_size;
	int	i;
	int	j;
	int	px;
	int	py;

	tile_size = 10;
	i = 0;
	while (i < tile_size)
	{
		j = 0;
		while (j < tile_size)
		{
			px = 20 + x * tile_size + j;
			py = 20 + y * tile_size + i;
			if (px >= 20 && px < 220 && py >= 20 && py < 220)
				ft_put_pixel(data, px, py, color);
			j++;
		}
		i++;
	}
}

static int	ft_get_minimap_tile_color(char tile)
{
	if (tile == '1')
		return (0x505050);
	else if (tile == '0' || tile == 'N' || tile == 'S'
		|| tile == 'E' || tile == 'W')
		return (0x2A2A2A);
	return (0x1A1A1A);
}

void	ft_draw_minimap(t_data *data)
{
	int			start;
	int			grid_x;
	int			grid_y;
	int			x;
	int			y;
	int			view_range;
	int			px;
	int			py;
	t_map_info	info;

	ft_draw_minimap_border(data, 200, 20);
	start = ft_get_map_start(data->map);
	ft_get_map_dimensions(data->map, start, &info);
	view_range = 10;
	y = -view_range;
	while (y < view_range)
	{
		x = -view_range;
		while (x < view_range)
		{
			grid_x = (int)data->player.x + x;
			grid_y = (int)data->player.y + y;
			if (grid_x >= 0 && grid_y >= 0 && grid_x < info.width 
				&& grid_y < info.height && data->map[start + grid_y]
				&& grid_x < (int)ft_strlen(data->map[start + grid_y])
				&& data->map[start + grid_y][grid_x])
			{
				px = x + view_range;
				py = y + view_range;
				ft_draw_minimap_tile(data, px, py, 
					ft_get_minimap_tile_color(data->map[start + grid_y][grid_x]));
			}
			x++;
		}
		y++;
	}
}

static void	ft_draw_fov_lines(t_data *data, int center_x, int center_y)
{
	t_draw_pos	start;
	t_draw_pos	end;
	double		fov;
	double		angle_left;
	double		angle_right;

	fov = PI / 3;
	angle_left = data->player.angle - fov / 2;
	angle_right = data->player.angle + fov / 2;
	start.x = center_x;
	start.y = center_y;
	start.color = 0x404040;
	end.x = center_x + (int)(cos(angle_left) * 30);
	end.y = center_y + (int)(sin(angle_left) * 30);
	end.color = 0x404040;
	ft_draw_line(data, start, end);
	end.x = center_x + (int)(cos(angle_right) * 30);
	end.y = center_y + (int)(sin(angle_right) * 30);
	ft_draw_line(data, start, end);
}

void	ft_draw_player(t_data *data)
{
	t_draw_pos	player;
	t_draw_pos	start;
	t_draw_pos	end;
	int			center_x;
	int			center_y;

	center_x = 120;
	center_y = 120;
	ft_draw_fov_lines(data, center_x, center_y);
	player.size = 8;
	player.x = center_x - player.size / 2;
	player.y = center_y - player.size / 2;
	player.color = 0xFFFFFF;
	ft_draw_square(data, player);
	start.x = center_x;
	start.y = center_y;
	start.color = 0xFF0000;
	end.x = center_x + (int)(cos(data->player.angle) * 20);
	end.y = center_y + (int)(sin(data->player.angle) * 20);
	end.color = 0xFF0000;
	ft_draw_line(data, start, end);
}
