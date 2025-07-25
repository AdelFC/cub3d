/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 15:57:09 by afodil-c          #+#    #+#             */
/*   Updated: 2025/07/21 15:57:14 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	ft_put_pixel(t_data *data, int x, int y, int color)
{
	char	*dst;
	int		bpp;
	int		line_len;
	int		endian;

	if (x < 0 || x >= WIN_WIDTH || y < 0 || y >= WIN_HEIGHT)
		return ;
	dst = mlx_get_data_addr(data->img->img, &bpp, &line_len, &endian);
	dst += (y * line_len + x * (bpp / 8));
	*(unsigned int *)dst = color;
}

static void	ft_draw_background(t_data *data)
{
	int	x;
	int	y;
	int	half_height;

	half_height = WIN_HEIGHT / 2;
	y = 0;
	while (y < WIN_HEIGHT)
	{
		x = 0;
		while (x < WIN_WIDTH)
		{
			if (y < half_height)
				ft_put_pixel(data, x, y, data->color_ceiling);
			else
				ft_put_pixel(data, x, y, data->color_floor);
			x++;
		}
		y++;
	}
}

int	ft_render_frame(t_data *data)
{
	ft_draw_background(data);
	mlx_put_image_to_window(data->mlx, data->win, data->img->img, 0, 0);
	return (SUCCESS);
}
