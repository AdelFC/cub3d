/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/26 00:52:18 by afodil-c          #+#    #+#             */
/*   Updated: 2025/07/26 17:31:14 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	ft_put_pixel(t_data *data, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || x >= WIN_WIDTH || y < 0 || y >= WIN_HEIGHT)
		return ;
	dst = data->img->addr + (y * data->img->line_len + x * (data->img->bpp / 8));
	*(unsigned int *)dst = color;
}

void	ft_draw_square(t_data *data, int x, int y, int size, int color)
{
	int	i;
	int	j;

	i = 0;
	while (i < size)
	{
		j = 0;
		while (j < size)
		{
			ft_put_pixel(data, x + j, y + i, color);
			j++;
		}
		i++;
	}
}

static void	ft_init_line_params(t_line *line, int x0, int y0, int x1, int y1)
{
	line->dx = abs(x1 - x0);
	line->dy = abs(y1 - y0);
	line->sx = 1;
	line->sy = 1;
	if (x0 > x1)
		line->sx = -1;
	if (y0 > y1)
		line->sy = -1;
	line->err = line->dx - line->dy;
}

static void	ft_update_line_pos(t_line *line, int *x0, int *y0)
{
	int	e2;

	e2 = 2 * line->err;
	if (e2 > -(line->dy))
	{
		line->err -= line->dy;
		*x0 += line->sx;
	}
	if (e2 < line->dx)
	{
		line->err += line->dx;
		*y0 += line->sy;
	}
}

void	ft_draw_line(t_data *data, int x0, int y0, int x1, int y1, int color)
{
	t_line	line;

	ft_init_line_params(&line, x0, y0, x1, y1);
	while (x0 != x1 || y0 != y1)
	{
		ft_put_pixel(data, x0, y0, color);
		ft_update_line_pos(&line, &x0, &y0);
	}
	ft_put_pixel(data, x0, y0, color);
}
