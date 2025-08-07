/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_3d.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 22:42:06 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/08 00:49:05 by afodil-c         ###   ########.fr       */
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
	if (ray->hit_side == 0)
		return (&data->texture_north);
	else if (ray->hit_side == 1)
		return (&data->texture_south);
	else if (ray->hit_side == 2)
		return (&data->texture_west);
	else
		return (&data->texture_east);
}

static int	get_texture_color(t_img *texture, int tex_x, int tex_y)
{
	char	*pixel;
	int		color;

	if (tex_x < 0)
		tex_x = 0;
	if (tex_x >= texture->width)
		tex_x = texture->width - 1;
	if (tex_y < 0)
		tex_y = 0;
	if (tex_y >= texture->height)
		tex_y = texture->height - 1;
	pixel = texture->addr + (tex_y * texture->line_len + tex_x * (texture->bpp / 8));
	color = *(unsigned int *)pixel;
	return (color);
}

static void	draw_wall_column(t_data *data, int x, t_ray_hit *ray)
{
	int		wall_height;
	int		draw_start;
	int		draw_end;
	t_img	*texture;
	int		tex_x;
	int		tex_y;
	double	step;
	double	tex_pos;
	int		y;
	int		color;

	if (ray->distance < 0.1)
		ray->distance = 0.1;
	wall_height = (int)(WIN_HEIGHT / ray->distance);
	draw_start = (WIN_HEIGHT - wall_height) / 2;
	draw_end = (WIN_HEIGHT + wall_height) / 2;
	texture = get_wall_texture(data, ray);
	tex_x = (int)(ray->wall_x * texture->width);
	if (tex_x < 0)
		tex_x = 0;
	if (tex_x >= texture->width)
		tex_x = texture->width - 1;
	if (ray->hit_side == 0 || ray->hit_side == 3)
		tex_x = texture->width - tex_x - 1;
	step = (double)texture->height / wall_height;
	tex_pos = 0;
	if (draw_start < 0)
	{
		tex_pos = -draw_start * step;
		draw_start = 0;
	}
	if (draw_end >= WIN_HEIGHT)
		draw_end = WIN_HEIGHT - 1;
	y = draw_start;
	while (y <= draw_end)
	{
		tex_y = (int)tex_pos;
		color = get_texture_color(texture, tex_x, tex_y);
		ft_put_pixel(data, x, y, color);
		tex_pos += step;
		y++;
	}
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
