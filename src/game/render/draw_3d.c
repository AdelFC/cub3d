/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_3d.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 22:42:06 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/10 01:04:40 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * ft_draw_background - Draw ceiling and floor colors
 */
static void	ft_draw_background(t_data *data)
{
	int	pixel_x;
	int	pixel_y;
	int	middle_screen;

	middle_screen = WINDOW_HEIGHT / 2;
	pixel_y = 0;
	while (pixel_y < WINDOW_HEIGHT)
	{
		pixel_x = 0;
		while (pixel_x < WINDOW_WIDTH)
		{
			if (pixel_y < middle_screen)
				ft_put_pixel(data, pixel_x, pixel_y, data->color_ceiling);
			else
				ft_put_pixel(data, pixel_x, pixel_y, data->color_floor);
			pixel_x++;
		}
		pixel_y++;
	}
}

/**
 * get_wall_texture - Select texture based on wall orientation
 */
static t_img	*ft_get_wall_texture(t_data *data, t_ray_hit *ray)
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

/**
 * draw_wall_column - Draw one vertical slice of wall with texture
 */
static void	ft_draw_wall_column(t_data *data, int screen_x, t_ray_hit *ray)
{
	t_wall_info	wall;
	int			texture_column;

	ft_init_wall_info(&wall);
	ft_calculate_wall_dimensions(&wall, ray->distance);
	wall.texture = ft_get_wall_texture(data, ray);
	texture_column = (int)(ray->wall_x * wall.texture->width);
	if (texture_column < 0)
		texture_column = 0;
	if (texture_column >= wall.texture->width)
		texture_column = wall.texture->width - 1;
	wall.tex_x = texture_column;
	ft_draw_textured_line(data, screen_x, &wall);
}

/**
 * ft_render_3d_view - Main 3D rendering function
 *
 * Draws background, casts all rays, draws wall columns, frees memory
 */
void	ft_render_3d_view(t_data *data)
{
	t_ray_hit	*all_rays;
	int			column_index;

	ft_draw_background(data);
	all_rays = ft_cast_all_rays(data);
	if (!all_rays)
		return ;
	column_index = 0;
	while (column_index < WINDOW_WIDTH)
	{
		ft_draw_wall_column(data, column_index, &all_rays[column_index]);
		column_index++;
	}
	free(all_rays);
}
