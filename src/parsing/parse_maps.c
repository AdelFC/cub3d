/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_maps.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 20:28:27 by afodil-c          #+#    #+#             */
/*   Updated: 2025/07/26 17:13:47 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	ft_find_map_start(char **lines)
{
	int	count;
	int	i;

	count = 0;
	i = 0;
	while (lines[i] && count < 6)
	{
		if (ft_is_line_empty(lines[i]) == ERROR)
			count++;
		i++;
	}
	while (lines[i] && ft_is_line_empty(lines[i]) == SUCCESS)
		i++;
	return (i);
}

static int	ft_check_empty_map_line(char **lines, int start)
{
	int	i;

	i = start;
	while (lines[i])
	{
		if (ft_is_line_empty(lines[i]) == SUCCESS)
			return (ft_printf_error(ERR_EMPTY_LINE_MAP), ERROR);
		i++;
	}
	return (SUCCESS);
}

static int	ft_check_unique_player(char **lines, int start)
{
	int	i;
	int	j;
	int	player;

	player = 0;
	i = start;
	while (lines[i])
	{
		j = 0;
		while (lines[i][j])
		{
			if (lines[i][j] == 'N' || lines[i][j] == 'S'
				|| lines[i][j] == 'E' || lines[i][j] == 'W')
				player++;
			j++;
		}
		i++;
	}
	if (player != 1)
		return (ft_printf_error(ERR_INVALID_PLAYER_COUNT), ERROR);
	return (SUCCESS);
}

int	ft_parse_map(t_data *data)
{
	int	start;

	start = ft_find_map_start(data->map);
	if (ft_check_empty_map_line(data->map, start) == ERROR)
		return (ERROR);
	if (ft_check_map_chars(data->map, start) == ERROR)
		return (ERROR);
	if (ft_check_unique_player(data->map, start) == ERROR)
		return (ERROR);
	if (ft_check_map_closed(data->map, start) == ERROR)
		return (ERROR);
	ft_init_player_position(data, data->map, start);
	return (SUCCESS);
}
