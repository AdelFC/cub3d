/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_3d.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 22:42:06 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/07 22:42:23 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	ft_draw_background(t_data *data)
{
	int	x;
	int	y;

	y = 0;
	while (y < WIN_HEIGHT)
	{
		x = 0;
		while (x < WIN_WIDTH)
		{
			if (y < WIN_HEIGHT / 2)
				ft_put_pixel(data, x, y, data->color_ceiling);
			else
				ft_put_pixel(data, x, y, data->color_floor);
			x++;
		}
		y++;
	}
}

static int	get_wall_color(t_ray_hit *ray)
{
	if (ray->hit_side == 0 || ray->hit_side == 1)
		return (0x808080);
	else
		return (0xA0A0A0);
}

static void	draw_wall_column(t_data *data, int x, t_ray_hit *ray)
{
	int		wall_height;
	int		draw_start;
	int		draw_end;
	int		color;

	if (ray->distance < 0.1)
		ray->distance = 0.1;
	wall_height = (int)(WIN_HEIGHT / ray->distance);
	draw_start = (WIN_HEIGHT - wall_height) / 2;
	draw_end = (WIN_HEIGHT + wall_height) / 2;
	if (draw_start < 0)
		draw_start = 0;
	if (draw_end >= WIN_HEIGHT)
		draw_end = WIN_HEIGHT - 1;
	color = get_wall_color(ray);
	ft_draw_vertical_line(data, x, draw_start, draw_end, color);
}

void	ft_render_3d_view(t_data *data)
{
	t_ray_hit	*rays;
	int			x;

	ft_draw_background(data);
	rays = ft_cast_all_rays(data);
	if (!rays)
		return;
	x = 0;
	while (x < WIN_WIDTH)
	{
		draw_wall_column(data, x, &rays[x]);
		x++;
	}
	free(rays);
}
