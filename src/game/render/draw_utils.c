/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/26 00:52:18 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/08 18:31:45 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	ft_put_pixel(t_data *data, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || x >= WIN_WIDTH || y < 0 || y >= WIN_HEIGHT)
		return ;
	dst = data->img->addr + (y * data->img->line_len + x * (data->img->bpp
				/ 8));
	*(unsigned int *)dst = color;
}

void	ft_draw_square(t_data *data, t_draw_pos pos)
{
	int	i;
	int	j;

	i = 0;
	while (i < pos.size)
	{
		j = 0;
		while (j < pos.size)
		{
			ft_put_pixel(data, pos.x + j, pos.y + i, pos.color);
			j++;
		}
		i++;
	}
}

static void	ft_init_line_params(t_line *line, t_draw_pos start, t_draw_pos end)
{
	line->dx = abs(end.x - start.x);
	line->dy = abs(end.y - start.y);
	line->sx = 1;
	line->sy = 1;
	if (start.x > end.x)
		line->sx = -1;
	if (start.y > end.y)
		line->sy = -1;
	line->err = line->dx - line->dy;
}

static void	ft_update_line_pos(t_line *line, int *x0, int *y0)
{
	int	l;

	l = 2 * line->err;
	if (l > -(line->dy))
	{
		line->err -= line->dy;
		*x0 += line->sx;
	}
	if (l < line->dx)
	{
		line->err += line->dx;
		*y0 += line->sy;
	}
}

void	ft_draw_line(t_data *data, t_draw_pos start, t_draw_pos end)
{
	t_line	line;

	ft_init_line_params(&line, start, end);
	while (start.x != end.x || start.y != end.y)
	{
		ft_put_pixel(data, start.x, start.y, start.color);
		ft_update_line_pos(&line, &start.x, &start.y);
	}
	ft_put_pixel(data, start.x, start.y, start.color);
}
