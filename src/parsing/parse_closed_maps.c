/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_closed_maps.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 00:16:08 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/08 18:45:15 by afodil-c         ###   ########.fr       */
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
		len = 0;
		while (map[i][len])
			len++;
		if (len > *width)
			*width = len;
		i++;
	}
	*height = i;
}

static void	ft_fill_map_line(char *dst, char *src, int width)
{
	int	len;

	len = 0;
	while (src[len])
		len++;
	ft_memcpy(dst, src, len);
	while (len < width)
		dst[len++] = 32;
	dst[width] = 0;
}

char	**ft_dup_map_rect(char **map, int *height, int *width)
{
	char	**dup;
	int		i;

	ft_get_map_rect_size(map, height, width);
	dup = malloc(sizeof(char *) * (*height + 1));
	if (!dup)
		return (NULL);
	i = 0;
	while (i < *height)
	{
		dup[i] = malloc(*width + 1);
		if (!dup[i])
		{
			ft_free_rect_map(dup, i);
			return (NULL);
		}
		ft_fill_map_line(dup[i], map[i], *width);
		i++;
	}
	dup[i] = NULL;
	return (dup);
}

int	ft_flood_fill(char **map, t_map_check *check)
{
	if (check->y < 0 || check->x < 0 || check->y >= check->h
		|| check->x >= check->w)
		return (ERROR);
	if (map[check->y][check->x] == '1' || map[check->y][check->x] == 'x')
		return (SUCCESS);
	if (map[check->y][check->x] == 32)
		return (ERROR);
	map[check->y][check->x] = 'x';
	check->y++;
	if (ft_flood_fill(map, check) == ERROR)
		return (ERROR);
	check->y -= 2;
	if (ft_flood_fill(map, check) == ERROR)
		return (ERROR);
	check->y++;
	check->x++;
	if (ft_flood_fill(map, check) == ERROR)
		return (ERROR);
	check->x -= 2;
	if (ft_flood_fill(map, check) == ERROR)
		return (ERROR);
	check->x++;
	return (SUCCESS);
}
