/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_params.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 20:29:11 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/10 15:18:41 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	ft_parse_texture_line(char *line, char **dest)
{
	char	*path;
	int		i;

	i = 0;
	while (line[i] == 32 || line[i] == 9)
		i++;
	while (line[i] && line[i] != 32 && line[i] != 9)
		i++;
	while (line[i] == 32 || line[i] == 9)
		i++;
	if (*dest)
		return (ft_printf_error(ERR_DUPLICATE_TEXTURE), ERROR);
	path = ft_strdup(line + i);
	if (!path)
		return (ft_printf_error(ERR_ALLOC), ERROR);
	*dest = path;
	return (SUCCESS);
}

static int	ft_validate_color_value(char *str)
{
	int	i;
	int	value;

	i = 0;
	while (str[i] == 32 || str[i] == 9)
		i++;
	if (!str[i] || str[i] < '0' || str[i] > '9')
		return (-1);
	value = 0;
	while (str[i] >= '0' && str[i] <= '9')
	{
		value = value * 10 + (str[i] - '0');
		if (value > 255)
			return (-1);
		i++;
	}
	while (str[i] == 32 || str[i] == 9)
		i++;
	if (str[i] != '\0')
		return (-1);
	return (value);
}

static int	ft_parse_rgb_values(char **rgb, int *r, int *g, int *b)
{
	*r = ft_validate_color_value(rgb[0]);
	*g = ft_validate_color_value(rgb[1]);
	*b = ft_validate_color_value(rgb[2]);
	if (*r == -1 || *g == -1 || *b == -1)
		return (ERROR);
	return (SUCCESS);
}

int	ft_parse_color_line(char *line, int *dest)
{
	char	**rgb;
	int		r;
	int		g;
	int		b;
	int		i;

	i = 0;
	while (line[i] == 32 || line[i] == 9)
		i++;
	while (line[i] && line[i] != 32 && line[i] != 9)
		i++;
	while (line[i] == 32 || line[i] == 9)
		i++;
	if (*dest != 0)
		return (ft_printf_error(ERR_DUPLICATE_COLOR), ERROR);
	rgb = ft_split(line + i, ',');
	if (!rgb || !rgb[0] || !rgb[1] || !rgb[2] || rgb[3])
		return (ft_free_tab(rgb),
			ft_printf_error(ERR_INVALID_COLOR_FORMAT), ERROR);
	if (ft_parse_rgb_values(rgb, &r, &g, &b) == ERROR)
		return (ft_free_tab(rgb),
			ft_printf_error(ERR_COLOR_OUT_OF_RANGE), ERROR);
	ft_free_tab(rgb);
	*dest = (r << 16) | (g << 8) | b;
	return (SUCCESS);
}

int	ft_parse_params(t_data *data)
{
	int		i;
	int		count;

	i = 0;
	count = 0;
	while (data->map[i] && count < 6)
	{
		if (ft_is_line_empty(data->map[i]) == SUCCESS)
		{
			i++;
			continue ;
		}
		if (ft_process_param_line(data->map, i, data) == SUCCESS)
			count++;
		else
			return (ERROR);
		i++;
	}
	if (count < 6)
		return (ft_printf_error(ERR_MISSING_PARAMS), ERROR);
	return (SUCCESS);
}
