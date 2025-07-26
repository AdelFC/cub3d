/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_params.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 20:29:11 by afodil-c          #+#    #+#             */
/*   Updated: 2025/07/26 17:12:21 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	ft_prefix(char *line, char *prefix)
{
	int	i;

	i = 0;
	while (prefix[i])
	{
		if (line[i] != prefix[i])
			return (ERROR);
		i++;
	}
	if (line[i] == 32 || line[i] == 9)
		return (SUCCESS);
	return (ERROR);
}

static int	ft_parse_texture_line(char *line, char **dest)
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

static int	ft_parse_color_line(char *line, int *dest)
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
	rgb = ft_split(line + i, ',');
	if (!rgb || !rgb[0] || !rgb[1] || !rgb[2])
		return (ft_printf_error(ERR_INVALID_COLOR_FORMAT), ERROR);
	r = ft_atoi(rgb[0]);
	g = ft_atoi(rgb[1]);
	b = ft_atoi(rgb[2]);
	ft_free_tab(rgb);
	if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255)
		return (ft_printf_error(ERR_COLOR_OUT_OF_RANGE), ERROR);
	*dest = (r << 16) | (g << 8) | b;
	return (SUCCESS);
}

static int	ft_process_param_line(char **lines, int i, t_data *data)
{
	if (ft_prefix(lines[i], "NO") == SUCCESS)
		return (ft_parse_texture_line(lines[i], &data->texture_no));
	else if (ft_prefix(lines[i], "SO") == SUCCESS)
		return (ft_parse_texture_line(lines[i], &data->texture_so));
	else if (ft_prefix(lines[i], "WE") == SUCCESS)
		return (ft_parse_texture_line(lines[i], &data->texture_we));
	else if (ft_prefix(lines[i], "EA") == SUCCESS)
		return (ft_parse_texture_line(lines[i], &data->texture_ea));
	else if (ft_prefix(lines[i], "F") == SUCCESS)
		return (ft_parse_color_line(lines[i], &data->color_floor));
	else if (ft_prefix(lines[i], "C") == SUCCESS)
		return (ft_parse_color_line(lines[i], &data->color_ceiling));
	else
		return (ft_printf_error(ERR_INVALID_PARAM_LINE, lines[i]), ERROR);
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
