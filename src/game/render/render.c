/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 15:57:09 by afodil-c          #+#    #+#             */
/*   Updated: 2025/07/29 00:03:42 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	ft_clear_image(t_data *data)
{
	int	x;
	int	y;

	y = 0;
	while (y < WIN_HEIGHT)
	{
		x = 0;
		while (x < WIN_WIDTH)
		{
			ft_put_pixel(data, x, y, 0x000000);
			x++;
		}
		y++;
	}
}

int	ft_render_frame(t_data *data)
{
	move_player(&data->player, data);
	ft_clear_image(data);
	ft_draw_minimap(data);
	ft_cast_rays_2d(data);
	ft_draw_player(data);
	mlx_put_image_to_window(data->mlx, data->win, data->img->img, 0, 0);
	return (SUCCESS);
}
