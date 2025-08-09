/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_minimap.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 00:45:00 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/10 01:05:37 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * ft_draw_minimap_background - Draw minimap background
 */
void	ft_draw_minimap_background(t_data *data, int size, int margin)
{
	int	x;
	int	y;
	int	color;

	color = COLOR_MINIMAP_BG;
	y = 0;
	while (y < size)
	{
		x = 0;
		while (x < size)
		{
			ft_put_pixel(data, margin + x, margin + y, color);
			x++;
		}
		y++;
	}
}

/**
 * ft_draw_minimap_border - Draw minimap border
 */
void	ft_draw_minimap_border(t_data *data, int size, int margin)
{
	t_draw_pos	pos;
	int			i;
	int			j;

	ft_draw_minimap_background(data, size, margin);
	pos.color = COLOR_MINIMAP_BORDER;
	i = 0;
	while (i < 2)
	{
		j = 0;
		while (j < size)
		{
			ft_put_pixel(data, margin + j, margin + i, pos.color);
			ft_put_pixel(data, margin + j, margin + size - 1 - i, pos.color);
			ft_put_pixel(data, margin + i, margin + j, pos.color);
			ft_put_pixel(data, margin + size - 1 - i, margin + j, pos.color);
			j++;
		}
		i++;
	}
}

/**
 * ft_draw_minimap_tile - Draw single minimap tile
 */
void	ft_draw_minimap_tile(t_data *data, t_minimap_tile tile)
{
	int	i;
	int	j;
	int	px;
	int	py;

	i = 0;
	while (i < MINIMAP_TILE_SIZE)
	{
		j = 0;
		while (j < MINIMAP_TILE_SIZE)
		{
			px = MINIMAP_MARGIN + tile.x * MINIMAP_TILE_SIZE + j;
			py = MINIMAP_MARGIN + tile.y * MINIMAP_TILE_SIZE + i;
			if (px >= MINIMAP_MARGIN && px < MINIMAP_MARGIN + MINIMAP_SIZE 
				&& py >= MINIMAP_MARGIN && py < MINIMAP_MARGIN + MINIMAP_SIZE)
				ft_put_pixel(data, px, py, tile.color);
			j++;
		}
		i++;
	}
}

/**
 * ft_get_minimap_tile_color - Get color for minimap tile type
 */
int	ft_get_minimap_tile_color(char tile)
{
	if (tile == '1')
		return (COLOR_MINIMAP_WALL);
	else if (tile == '0' || tile == 'N' || tile == 'S'
		|| tile == 'E' || tile == 'W')
		return (COLOR_MINIMAP_FLOOR);
	return (COLOR_MINIMAP_BG);
}
