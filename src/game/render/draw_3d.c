/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_3d.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 22:42:06 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/08 12:44:07 by afodil-c         ###   ########.fr       */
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

static t_img	*get_wall_texture(t_data *data, t_ray_hit *ray)
{
	if (ray->hit_side == WALL_NORTH)
		return (&data->texture_north);
	else if (ray->hit_side == WALL_SOUTH)
		return (&data->texture_south);
	else if (ray->hit_side == WALL_WEST)
		return (&data->texture_west);
	else
		return (&data->texture_east);
}

static void	draw_wall_column(t_data *data, int x, t_ray_hit *ray)
{
	t_wall_info	wall;

	init_wall_info(&wall);
	calculate_wall_dimensions(&wall, ray->distance);
	wall.texture = get_wall_texture(data, ray);
	wall.tex_x = (int)(ray->wall_x * wall.texture->width);
	if (wall.tex_x < 0)
		wall.tex_x = 0;
	if (wall.tex_x >= wall.texture->width)
		wall.tex_x = wall.texture->width - 1;
	draw_textured_line(data, x, &wall);
}

void	ft_render_3d_view(t_data *data)
{
	t_ray_hit	*rays;
	int			x;

	ft_draw_background(data);
	rays = ft_cast_all_rays(data);
	if (!rays)
		return ;
	x = 0;
	while (x < WIN_WIDTH)
	{
		draw_wall_column(data, x, &rays[x]);
		x++;
	}
	free(rays);
}
