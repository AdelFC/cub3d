/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_3d.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 17:58:19 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/09 00:36:14 by afodil-c         ###   ########.fr       */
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
	if (grid_x < 0 || grid_y < 0 || grid_x >= info->width
		|| grid_y >= info->height)
		return (ERROR);
	if (!data->map[map_start + grid_y] || !data->map[map_start
			+ grid_y][grid_x])
		return (ERROR);
	if (data->map[map_start + grid_y][grid_x] == '1')
		return (ERROR);
	return (SUCCESS);
}

static int	determine_wall_side(t_ray_calc *ray)
{
	if ((int)ray->prev_x != (int)ray->x)
	{
		if (ray->dx > 0)
			return (WALL_WEST);
		else
			return (WALL_EAST);
	}
	else if ((int)ray->prev_y != (int)ray->y)
	{
		if (ray->dy > 0)
			return (WALL_NORTH);
		else
			return (WALL_SOUTH);
	}
	return (WALL_NORTH);
}

static void	calculate_hit_info(t_ray_calc *ray, t_ray_hit *hit, t_data *data,
		double angle)
{
	double	dx;
	double	dy;
	double	euclidean_dist;

	dx = ray->x - data->player.x;
	dy = ray->y - data->player.y;
	euclidean_dist = sqrt(dx * dx + dy * dy);
	hit->perp_dist = euclidean_dist * cos(angle - data->player.angle);
	hit->distance = hit->perp_dist;
	hit->hit_side = determine_wall_side(ray);
	if (hit->hit_side == WALL_NORTH || hit->hit_side == WALL_SOUTH)
	{
		hit->wall_x = ray->x - (int)ray->x;
		if (hit->hit_side == WALL_NORTH)
			hit->wall_x = 1.0 - hit->wall_x;
	}
	else
	{
		hit->wall_x = ray->y - (int)ray->y;
		if (hit->hit_side == WALL_EAST)
			hit->wall_x = 1.0 - hit->wall_x;
	}
}

static void	cast_single_ray(t_data *data, double angle, t_ray_hit *hit,
		t_map_info *info)
{
	t_ray_calc	ray;
	int			steps;

	init_ray_calc(&ray, data, angle);
	steps = 0;
	while (steps < 5000)
	{
		ray.prev_x = ray.x;
		ray.prev_y = ray.y;
		ray.x += ray.dx;
		ray.y += ray.dy;
		if (is_wall_3d(ray.x, ray.y, data, info) == ERROR)
		{
			calculate_hit_info(&ray, hit, data, angle);
			return ;
		}
		steps++;
	}
	hit->distance = 100;
	hit->perp_dist = 100;
	hit->hit_side = WALL_NORTH;
	hit->wall_x = 0;
}

t_ray_hit	*ft_cast_all_rays(t_data *data)
{
	t_ray_hit	*rays;
	t_map_info	info;
	t_cast_info	cast;

	rays = malloc(sizeof(t_ray_hit) * WIN_WIDTH);
	if (!rays)
		return (NULL);
	info.start = ft_get_map_start(data->map);
	ft_get_map_dimensions(data->map, info.start, &info);
	cast.fov = PI / 3;
	cast.i = 0;
	while (cast.i < WIN_WIDTH)
	{
		cast.angle = data->player.angle - cast.fov / 2 + (cast.fov * cast.i
				/ WIN_WIDTH);
		cast_single_ray(data, cast.angle, &rays[cast.i], &info);
		cast.i++;
	}
	return (rays);
}
