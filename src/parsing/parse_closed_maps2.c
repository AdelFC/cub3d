/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_closed_maps2.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 18:35:35 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/08 18:35:44 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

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
			if (map[i][j] == '0' || map[i][j] == 'N' || map[i][j] == 'S'
				|| map[i][j] == 'E' || map[i][j] == 'W')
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

int	ft_check_map_closed(char **map, int start)
{
	t_map_check	check;
	int			res;

	check.dup = ft_dup_map_rect(map + start, &check.h, &check.w);
	if (!check.dup)
		return (ft_printf_error(ERR_ALLOC_MAP), ERROR);
	if (ft_find_spawn(map, &check.y, &check.x, start) == ERROR)
	{
		ft_free_rect_map(check.dup, check.h);
		return (ft_printf_error(ERR_NO_SPAWN), ERROR);
	}
	check.y = check.y - start;
	res = ft_flood_fill(check.dup, &check);
	ft_free_rect_map(check.dup, check.h);
	if (res == ERROR)
		return (ft_printf_error(ERR_MAP_NOT_CLOSED), ERROR);
	return (SUCCESS);
}
