/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_closed_maps2.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 18:35:35 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/11 12:52:06 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	ft_is_player_at_border(char **map, int y, int x, int start)
{
	int	map_y;
	int	len;

	map_y = y - start;
	if (map_y == 0)
		return (ERROR);
	if (!map[y + 1])
		return (ERROR);
	if (x == 0)
		return (ERROR);
	len = ft_strlen(map[y]);
	if (x == len - 1)
		return (ERROR);
	return (SUCCESS);
}

static int	ft_find_spawn(char **map, int *y, int *x, int start)
{
	int	i;
	int	j;

	i = start;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] == 'N' || map[i][j] == 'S' || map[i][j] == 'E'
				|| map[i][j] == 'W')
			{
				*y = i;
				*x = j;
				return (SUCCESS);
			}
			j++;
		}
		i++;
	}
	return (ERROR);
}

static int	ft_verify_spawn_in_dup_map(t_map_check *check)
{
	if (check->y < 0 || check->y >= check->h)
		return (ERROR);
	if (check->x < 0 || check->x >= check->w)
		return (ERROR);
	if (!check->dup[check->y])
		return (ERROR);
	if (check->dup[check->y][check->x] == 32)
		return (ERROR);
	if (check->dup[check->y][check->x] == '1')
		return (ERROR);
	return (SUCCESS);
}

static int	ft_check_map_closed_checks(char **map, int start,
		t_map_check *check)
{
	if (ft_find_spawn(map, &check->y, &check->x, start) == ERROR)
	{
		ft_free_rect_map(check->dup, check->h);
		return (ft_printf_error(ERR_NO_SPAWN), ERROR);
	}
	if (ft_is_player_at_border(map, check->y, check->x, start) == ERROR)
	{
		ft_free_rect_map(check->dup, check->h);
		return (ft_printf_error(ERR_PLAYER_AT_BORDER), ERROR);
	}
	check->y = check->y - start;
	if (ft_verify_spawn_in_dup_map(check) == ERROR)
	{
		ft_free_rect_map(check->dup, check->h);
		return (ft_printf_error(ERR_NO_SPAWN), ERROR);
	}
	return (SUCCESS);
}

int	ft_check_map_closed(char **map, int start)
{
	t_map_check	check;
	int			res;

	check.dup = ft_dup_map_rect(map + start, &check.h, &check.w);
	if (!check.dup)
		return (ft_printf_error(ERR_ALLOC_MAP), ERROR);
	if (ft_check_map_closed_checks(map, start, &check) == ERROR)
		return (ERROR);
	res = ft_flood_fill(check.dup, &check);
	ft_free_rect_map(check.dup, check.h);
	if (res == ERROR)
		return (ft_printf_error(ERR_MAP_NOT_CLOSED), ERROR);
	return (SUCCESS);
}
