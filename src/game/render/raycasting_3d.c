/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_3d.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 17:58:19 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/08 00:49:28 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	is_wall_3d(double x, double y, t_data *data, t_map_info *info)
{
	int	map_start;
	int	grid_x;
	int	grid_y;

	grid_x = (int)x;
	grid_y = (int)y;
	map_start = info->start;
	if (grid_x < 0 || grid_y < 0 || grid_x >= info->width || grid_y >= info->height)
		return (1);
	if (!data->map[map_start + grid_y] || !data->map[map_start + grid_y][grid_x])
		return (1);
	if (data->map[map_start + grid_y][grid_x] == '1')
		return (1);
	return (0);
}

static int	determine_wall_side(double ray_x, double ray_y, double prev_x, double prev_y)
{
	if ((int)prev_x != (int)ray_x)
	{
		if (prev_x < ray_x)
			return (2);
		else
			return (3);
	}
	else if ((int)prev_y != (int)ray_y)
	{
		if (prev_y < ray_y)
			return (0);
		else
			return (1);
	}
	return (0);
}

static void	cast_single_ray(t_data *data, double angle, t_ray_hit *hit, t_map_info *info)
{
	double	ray_x;
	double	ray_y;
	double	prev_x;
	double	prev_y;
	double	step_size;
	double	dx;
	double	dy;
	int		steps;

	ray_x = data->player.x;
	ray_y = data->player.y;
	
	step_size = 0.02;
	dx = cos(angle) * step_size;
	dy = sin(angle) * step_size;
	steps = 0;
	
	hit->ray_dir_x = cos(angle);
	hit->ray_dir_y = sin(angle);
	hit->px = data->player.x;
	hit->py = data->player.y;
	while (steps < 5000)
	{
		prev_x = ray_x;
		prev_y = ray_y;
		ray_x += dx;
		ray_y += dy;
		if (is_wall_3d(ray_x, ray_y, data, info))
		{
			hit->distance = sqrt((ray_x - data->player.x) * (ray_x - data->player.x) + 
			                    (ray_y - data->player.y) * (ray_y - data->player.y));
			hit->perp_dist = hit->distance * cos(angle - data->player.angle);
			hit->distance = hit->perp_dist;
			hit->hit_side = determine_wall_side(ray_x, ray_y, prev_x, prev_y);
			if (hit->hit_side == 0 || hit->hit_side == 1)
				hit->wall_x = prev_x - (int)prev_x;
			else
				hit->wall_x = prev_y - (int)prev_y;
			return;
		}
		steps++;
	}
	hit->distance = 100;
	hit->perp_dist = 100;
	hit->hit_side = 0;
	hit->wall_x = 0;
	hit->ray_dir_x = cos(angle);
	hit->ray_dir_y = sin(angle);
	hit->px = data->player.x;
	hit->py = data->player.y;
}

t_ray_hit	*ft_cast_all_rays(t_data *data)
{
	t_ray_hit	*rays;
	t_map_info	info;
	double		fov;
	double		angle;
	int			i;
	static int	frame_count = 0;

	rays = malloc(sizeof(t_ray_hit) * WIN_WIDTH);
	if (!rays)
		return (NULL);
	
	info.start = ft_get_map_start(data->map);
	ft_get_map_dimensions(data->map, info.start, &info);
	
	if (frame_count++ % 60 == 0)
		printf("Player pos: (%.2f, %.2f), angle: %.2f\n", 
			data->player.x, data->player.y, data->player.angle);
	fov = PI / 3;
	i = 0;
	while (i < WIN_WIDTH)
	{
		angle = data->player.angle - fov / 2 + (fov * i / WIN_WIDTH);
		cast_single_ray(data, angle, &rays[i], &info);
		i++;
	}
	
	return (rays);
}
