/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_utils2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 18:32:22 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/10 01:07:54 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * ft_draw_vertical_line - Draw vertical line
 */
void	ft_draw_vertical_line(t_data *data, t_draw_pos pos)
{
	int	y;

	if (pos.x < 0 || pos.x >= WINDOW_WIDTH)
		return ;
	if (pos.y < 0)
		pos.y = 0;
	if (pos.size >= WINDOW_HEIGHT)
		pos.size = WINDOW_HEIGHT - 1;
	y = pos.y;
	while (y <= pos.size)
	{
		ft_put_pixel(data, pos.x, y, pos.color);
		y++;
	}
}
