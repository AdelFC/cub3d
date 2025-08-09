/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_3d_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 12:24:36 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/10 01:02:31 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * init_wall_info - Initialize wall drawing structure to zero
 */
void	ft_init_wall_info(t_wall_info *wall)
{
	wall->height = 0;
	wall->draw_start = 0;
	wall->draw_end = 0;
	wall->tex_x = 0;
	wall->tex_pos = 0;
	wall->step = 0;
	wall->texture = NULL;
}

/**
 * calculate_wall_dimensions - Calculate wall height and screen position
 *
 * Uses distance to determine wall height, handles screen boundaries
 */
void	ft_calculate_wall_dimensions(t_wall_info *wall, double distance)
{
	double	safe_distance;
	int		screen_center;

	safe_distance = distance;
	if (safe_distance < 0.1)
		safe_distance = 0.1;
	wall->height = (int)(WINDOW_HEIGHT / safe_distance);
	screen_center = WINDOW_HEIGHT / 2;
	wall->draw_start = screen_center - wall->height / 2;
	wall->draw_end = screen_center + wall->height / 2;
	wall->step = 1.0 / wall->height;
	if (wall->draw_start < 0)
	{
		wall->tex_pos = -wall->draw_start * wall->step;
		wall->draw_start = 0;
	}
	if (wall->draw_end >= WINDOW_HEIGHT)
		wall->draw_end = WINDOW_HEIGHT - 1;
}

/**
 * get_texture_pixel - Extract pixel color from texture at coordinates
 */
static int	ft_get_texture_pixel(t_img *texture, int tex_x, double tex_pos)
{
	int		texture_y;
	int		pixel_offset;
	int		bytes_per_pixel;
	char	*pixel_address;

	texture_y = (int)(tex_pos * texture->height);
	if (texture_y < 0)
		texture_y = 0;
	if (texture_y >= texture->height)
		texture_y = texture->height - 1;
	bytes_per_pixel = texture->bpp / 8;
	pixel_offset = texture_y * texture->line_len + tex_x * bytes_per_pixel;
	pixel_address = texture->addr + pixel_offset;
	return (*(unsigned int *)pixel_address);
}

/**
 * draw_textured_line - Draw vertical line with texture mapping
 */
void	ft_draw_textured_line(t_data *data, int screen_x, t_wall_info *wall)
{
	int	screen_y;
	int	pixel_color;

	screen_y = wall->draw_start;
	while (screen_y <= wall->draw_end)
	{
		pixel_color = ft_get_texture_pixel(wall->texture, wall->tex_x,
				wall->tex_pos);
		ft_put_pixel(data, screen_x, screen_y, pixel_color);
		wall->tex_pos += wall->step;
		screen_y++;
	}
}
