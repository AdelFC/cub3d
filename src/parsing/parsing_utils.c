/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 20:29:27 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/10 15:16:48 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * ft_is_line_empty - Check if line contains only whitespace
 *
 * Returns SUCCESS if line contains only spaces, tabs, or newlines
 */
int	ft_is_line_empty(char *line)
{
	int	char_index;

	if (!line)
		return (ERROR);
	char_index = 0;
	while (line[char_index] == 32 || line[char_index] == 9
		|| line[char_index] == 10)
		char_index++;
	if (line[char_index] == '\0')
		return (SUCCESS);
	return (ERROR);
}

/**
 * ft_free_tab - Free null-terminated string array
 *
 * Frees each string in array then frees array itself
 */
void	ft_free_tab(char **string_array)
{
	int	string_index;

	if (!string_array)
		return ;
	string_index = 0;
	while (string_array[string_index])
	{
		free(string_array[string_index]);
		string_index++;
	}
	free(string_array);
}

/**
 * ft_free_rect_map - Free rectangular map with known height
 *
 * Frees map array when height is known, used for rectangular maps
 */
void	ft_free_rect_map(char **map, int map_height)
{
	int	row_index;

	row_index = 0;
	while (row_index < map_height)
	{
		free(map[row_index]);
		row_index++;
	}
	free(map);
}

int	ft_prefix(char *line, char *prefix)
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

int	ft_process_param_line(char **lines, int i, t_data *data)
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
