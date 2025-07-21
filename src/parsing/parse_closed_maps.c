/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_closed_maps.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 00:16:08 by afodil-c          #+#    #+#             */
/*   Updated: 2025/07/21 01:57:02 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	ft_get_map_rect_size(char **map, int *height, int *width)
{
    int	i;
    int	len;

    *height = 0;
    *width = 0;
    i = 0;
    while (map[i])
    {
        len = ft_strlen(map[i]);
        if (len > *width)
            *width = len;
        i++;
    }
    *height = i;
}

static char	**ft_dup_map_rect(char **map, int *height, int *width)
{
    int		i;
    int		len;
    char	**dup;

    ft_get_map_rect_size(map, height, width);
    dup = malloc(sizeof(char *) * (*height + 1));
    if (!dup)
        return (NULL);
    i = 0;
    while (i < *height)
    {
        dup[i] = malloc(*width + 1);
        if (!dup[i])
            return (NULL);
        len = ft_strlen(map[i]);
        ft_memcpy(dup[i], map[i], len);
        while (len < *width)
            dup[i][len++] = ' ';
        dup[i][*width] = '\0';
        i++;
    }
    dup[i] = NULL;
    return (dup);
}

static int	ft_flood_fill(char **map, int y, int x, int h, int w)
{
	if (y < 0 || x < 0 || y >= h || x >= w)
		return (ERROR);
	if (map[y][x] == '1' || map[y][x] == 'x')
		return (SUCCESS);
	if (map[y][x] == ' ')
		return (ERROR);
	map[y][x] = 'x';
	if (ft_flood_fill(map, y + 1, x, h, w) == ERROR)
		return (ERROR);
	if (ft_flood_fill(map, y - 1, x, h, w) == ERROR)
		return (ERROR);
	if (ft_flood_fill(map, y, x + 1, h, w) == ERROR)
		return (ERROR);
	if (ft_flood_fill(map, y, x - 1, h, w) == ERROR)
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
			if (map[i][j] == '0' || map[i][j] == 'N'
				|| map[i][j] == 'S' || map[i][j] == 'E'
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

int	ft_check_map_closed(char **map, int start)
{
	char	**dup;
	int		h;
	int		w;
	int		y;
	int		x;
	int		res;

	dup = ft_dup_map_rect(map + start, &h, &w);
	if (!dup)
		return (ft_printf_error(ERR_ALLOC_MAP), ERROR);
	if (ft_find_spawn(map, &y, &x, start) == ERROR)
	{
		ft_free_rect_map(dup, h);
		return (ft_printf_error(ERR_NO_SPAWN), ERROR);
	}
	res = ft_flood_fill(dup, y - start, x, h, w);
	ft_free_rect_map(dup, h);
	if (res == ERROR)
		return (ft_printf_error(ERR_MAP_NOT_CLOSED), ERROR);
	return (SUCCESS);
}
