/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_3d.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 17:58:19 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/10 02:29:19 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * is_wall_3d - Check if position contains wall
 */
static int	ft_is_wall_3d(double pos_x, double pos_y, t_data *data,
		t_map_info *info)
{
	int	grid_x;
	int	grid_y;
	int	map_start_line;

	grid_x = (int)pos_x;
	grid_y = (int)pos_y;
	map_start_line = info->start;
	if (grid_x < 0 || grid_y < 0)
		return (ERROR);
	if (grid_x >= info->width || grid_y >= info->height)
		return (ERROR);
	if (!data->map[map_start_line + grid_y])
		return (ERROR);
	if (!data->map[map_start_line + grid_y][grid_x])
		return (ERROR);
	if (data->map[map_start_line + grid_y][grid_x] == '1')
		return (ERROR);
	return (SUCCESS);
}

/**
 * determine_wall_side - Find which side of wall was hit
 */
static int	ft_determine_wall_side(t_ray_calc *ray)
{
	int	crossed_vertical;
	int	crossed_horizontal;

	crossed_vertical = ((int)ray->prev_x != (int)ray->x);
	crossed_horizontal = ((int)ray->prev_y != (int)ray->y);
	if (crossed_vertical && !crossed_horizontal)
	{
		if (ray->dx > 0)
			return (WALL_WEST);
		else
			return (WALL_EAST);
	}
	else if (crossed_horizontal && !crossed_vertical)
	{
		if (ray->dy > 0)
			return (WALL_NORTH);
		else
			return (WALL_SOUTH);
	}
	return (WALL_NORTH);
}

/**
 * calculate_hit_info - Calculate distance and texture data for wall hit
 */
static void	ft_calculate_hit_info(t_ray_calc *ray, t_ray_hit *hit,
		t_data *data, double ray_angle)
{
	double	euclidean_distance;
	double	angle_difference;

	euclidean_distance = ft_dist_btw_points(data->player.x, data->player.y,
			ray->x, ray->y);
	angle_difference = ray_angle - data->player.angle;
	hit->perp_dist = euclidean_distance * cos(angle_difference);
	hit->distance = hit->perp_dist;
	hit->hit_side = ft_determine_wall_side(ray);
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

/**
 * cast_single_ray - Cast one ray until it hits wall
 */
static void	ft_cast_single_ray(t_data *data, double ray_angle, t_ray_hit *hit,
		t_map_info *info)
{
	t_ray_calc	ray;
	int			step_count;

	init_ray_calc(&ray, data, ray_angle);
	step_count = 0;
	while (step_count < MAX_RAYCAST_STEPS)
	{
		ray.prev_x = ray.x;
		ray.prev_y = ray.y;
		ray.x += ray.dx;
		ray.y += ray.dy;
		if (ft_is_wall_3d(ray.x, ray.y, data, info) == ERROR)
		{
			ft_calculate_hit_info(&ray, hit, data, ray_angle);
			return ;
		}
		step_count++;
	}
	hit->distance = 100;
	hit->perp_dist = 100;
	hit->hit_side = WALL_NORTH;
	hit->wall_x = 0;
}

/**
 * ft_cast_all_rays - Cast rays for entire screen width
 *
 * Launches one ray per screen column, returns array of hit data
 */
t_ray_hit	*ft_cast_all_rays(t_data *data)
{
	t_ray_hit	*rays_array;
	t_map_info	map_info;
	t_cast_info	cast_params;
	int			rs;

	rays_array = malloc(sizeof(t_ray_hit) * WINDOW_WIDTH);
	if (!rays_array)
		return (NULL);
	map_info.start = ft_get_map_start(data->map);
	ft_get_map_dimensions(data->map, map_info.start, &map_info);
	cast_params.fov = FOV_ANGLE;
	cast_params.i = 0;
	rs = 1;
	while (cast_params.i < WINDOW_WIDTH)
	{
		cast_params.angle = data->player.angle - cast_params.fov / 2
			+ (cast_params.fov * cast_params.i / WINDOW_WIDTH);
		ft_cast_single_ray(data, cast_params.angle,
			&rays_array[cast_params.i], &map_info);
		cast_params.i += rs;
		if (rs > 1 && cast_params.i < WINDOW_WIDTH)
			rays_array[cast_params.i - 1] = rays_array[cast_params.i - rs];
	}
	return (rays_array);
}
