/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_minimap2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 16:35:51 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/10 01:06:00 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	ft_draw_map_tiles(t_data *data, t_minimap_info *m)
{
	t_minimap_tile	tile;

	m->grid_x = (int)data->player.x + m->x;
	m->grid_y = (int)data->player.y + m->y;
	if (m->grid_x >= 0 && m->grid_y >= 0 && m->grid_x < m->info.width
		&& m->grid_y < m->info.height && data->map[m->start + m->grid_y]
		&& m->grid_x < (int)ft_strlen(data->map[m->start + m->grid_y])
		&& data->map[m->start + m->grid_y][m->grid_x])
	{
		tile.x = m->x + m->view_range;
		tile.y = m->y + m->view_range;
		tile.color = ft_get_minimap_tile_color(data->map[m->start
				+ m->grid_y][m->grid_x]);
		ft_draw_minimap_tile(data, tile);
	}
}

/**
 * ft_draw_minimap - Draw complete minimap
 */
void	ft_draw_minimap(t_data *data)
{
	t_minimap_info	m;

	ft_draw_minimap_border(data, MINIMAP_SIZE, MINIMAP_MARGIN);
	m.start = ft_get_map_start(data->map);
	ft_get_map_dimensions(data->map, m.start, &m.info);
	m.view_range = MINIMAP_VIEW_RANGE;
	m.y = -m.view_range;
	while (m.y < m.view_range)
	{
		m.x = -m.view_range;
		while (m.x < m.view_range)
		{
			ft_draw_map_tiles(data, &m);
			m.x++;
		}
		m.y++;
	}
}

static void	ft_draw_fov_lines(t_data *data, int center_x, int center_y)
{
	t_draw_pos	start;
	t_draw_pos	end;
	double		angle[2];

	angle[0] = data->player.angle - FOV_ANGLE / 2;
	angle[1] = data->player.angle + FOV_ANGLE / 2;
	start.x = center_x;
	start.y = center_y;
	start.color = COLOR_MINIMAP_FOV;
	end.x = center_x + (int)(cos(angle[0]) * MINIMAP_FOV_LENGTH);
	end.y = center_y + (int)(sin(angle[0]) * MINIMAP_FOV_LENGTH);
	end.color = COLOR_MINIMAP_FOV;
	ft_draw_line(data, start, end);
	end.x = center_x + (int)(cos(angle[1]) * MINIMAP_FOV_LENGTH);
	end.y = center_y + (int)(sin(angle[1]) * MINIMAP_FOV_LENGTH);
	ft_draw_line(data, start, end);
}

/**
 * ft_draw_player - Draw player on minimap
 *
 * Renders player dot, direction line, and field of view indicators
 */
void	ft_draw_player(t_data *data)
{
	t_draw_pos	player;
	t_draw_pos	dir[2];

	ft_draw_fov_lines(data, MINIMAP_CENTER_X, MINIMAP_CENTER_Y);
	player.size = MINIMAP_PLAYER_SIZE;
	player.x = MINIMAP_CENTER_X - player.size / 2;
	player.y = MINIMAP_CENTER_Y - player.size / 2;
	player.color = COLOR_PLAYER;
	ft_draw_square(data, player);
	dir[0].x = MINIMAP_CENTER_X;
	dir[0].y = MINIMAP_CENTER_Y;
	dir[0].color = COLOR_PLAYER_DIR;
	dir[1].x = MINIMAP_CENTER_X + (int)(cos(data->player.angle) * MINIMAP_PLAYER_DIR_LENGTH);
	dir[1].y = MINIMAP_CENTER_Y + (int)(sin(data->player.angle) * MINIMAP_PLAYER_DIR_LENGTH);
	dir[1].color = COLOR_PLAYER_DIR;
	ft_draw_line(data, dir[0], dir[1]);
}
