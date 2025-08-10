/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_check_maps.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 00:13:21 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/10 15:02:29 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	ft_is_map_char(char c)
{
	if (c == '0' || c == '1'
		|| c == 'N' || c == 'S'
		|| c == 'E' || c == 'W'
		|| c == ' ')
		return (SUCCESS);
	return (ERROR);
}

int	ft_check_map_chars(char **map, int start)
{
	int	i;
	int	j;

	i = start;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (ft_is_map_char(map[i][j]) == ERROR)
				return (ft_printf_error(ERR_INVALID_MAP_CHAR), ERROR);
			j++;
		}
		i++;
	}
	return (SUCCESS);
}
