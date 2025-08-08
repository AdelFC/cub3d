/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_3d_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 12:24:36 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/08 12:29:24 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	init_wall_info(t_wall_info *wall)
{
	wall->height = 0;
	wall->draw_start = 0;
	wall->draw_end = 0;
	wall->tex_x = 0;
	wall->tex_pos = 0;
}

void	calculate_wall_dimensions(t_wall_info *wall, double distance)
{
	if (distance < 0.1)
		distance = 0.1;
	wall->height = (int)(WIN_HEIGHT / distance);
	wall->draw_start = (WIN_HEIGHT - wall->height) / 2;
	wall->draw_end = (WIN_HEIGHT + wall->height) / 2;
	wall->step = (double)1.0 / wall->height;
	if (wall->draw_start < 0)
	{
		wall->tex_pos = -wall->draw_start * wall->step;
		wall->draw_start = 0;
	}
	if (wall->draw_end >= WIN_HEIGHT)
		wall->draw_end = WIN_HEIGHT - 1;
}

static int	get_texture_pixel(t_img *texture, int tex_x, double tex_pos)
{
	char	*pixel;
	int		tex_y;

	tex_y = (int)(tex_pos * texture->height);
	if (tex_y < 0)
		tex_y = 0;
	if (tex_y >= texture->height)
		tex_y = texture->height - 1;
	pixel = texture->addr + (tex_y * texture->line_len + tex_x * (texture->bpp
				/ 8));
	return (*(unsigned int *)pixel);
}

void	draw_textured_line(t_data *data, int x, t_wall_info *wall)
{
	int	y;
	int	color;

	y = wall->draw_start;
	while (y <= wall->draw_end)
	{
		color = get_texture_pixel(wall->texture, wall->tex_x, wall->tex_pos);
		ft_put_pixel(data, x, y, color);
		wall->tex_pos += wall->step;
		y++;
	}
}
