/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/29 00:00:00 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/09 17:26:26 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	is_wall(int x, int y, t_data *data)
{
	int			start;
	t_map_info	info;

	start = ft_get_map_start(data->map);
	ft_get_map_dimensions(data->map, start, &info);
	if (x < 0 || y < 0 || x >= info.width || y >= info.height)
		return (1);
	if (!data->map[start + y] || !data->map[start + y][x])
		return (1);
	if (data->map[start + y][x] == '1')
		return (1);
	return (0);
}

static void	draw_ray_pixel(t_data *data, double x, double y)
{
	t_map_info	info;
	int			px;
	int			py;

	info.start = ft_get_map_start(data->map);
	ft_get_map_dimensions(data->map, info.start, &info);
	ft_calculate_tile_size(&info);
	px = (int)(x * info.tile_size) + info.offset_x;
	py = (int)(y * info.tile_size) + info.offset_y;
	ft_put_pixel(data, px, py, 0xFF0000);
	ft_put_pixel(data, px + 1, py, 0xFF0000);
	ft_put_pixel(data, px, py + 1, 0xFF0000);
	ft_put_pixel(data, px + 1, py + 1, 0xFF0000);
}

static void	cast_ray(t_data *data, double angle)
{
	double	x;
	double	y;
	double	dx;
	double	dy;
	int		steps;

	x = data->player.x;
	y = data->player.y;
	dx = cos(angle) * 0.02;
	dy = sin(angle) * 0.02;
	steps = 0;
	while (steps < 1000)
	{
		if (is_wall((int)x, (int)y, data))
			break ;
		draw_ray_pixel(data, x, y);
		x += dx;
		y += dy;
		steps++;
	}
}

/**
 * ft_cast_rays_2d - Cast rays for 2D debugging view
 *
 * Renders multiple rays for 2D visualization of field of view
 */
void	ft_cast_rays_2d(t_data *data)
{
	double	angle;
	double	fov;
	int		ray;
	int		total_rays;

	fov = PI / 3;
	total_rays = 300;
	ray = 0;
	while (ray < total_rays)
	{
		angle = data->player.angle - fov / 2 + (fov * ray / total_rays);
		cast_ray(data, angle);
		ray++;
	}
}
