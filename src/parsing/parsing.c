/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 16:42:55 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/10 01:06:56 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * ft_check_extension - Verify file has .cub extension
 *
 * Validates filename ends with exactly ".cub" extension
 */
static int	ft_check_extension(char *filename)
{
	int	file_length;

	file_length = ft_strlen(filename);
	if (file_length < 5)
		return (ERROR);
	if (filename[file_length - 4] != '.' || filename[file_length - 3] != 'c'
		|| filename[file_length - 2] != 'u' || filename[file_length - 1] != 'b')
		return (ERROR);
	return (SUCCESS);
}

/**
 * ft_count_lines - Count total lines in file
 *
 * Reads entire file to determine number of lines for memory allocation
 */
static int	ft_count_lines(int fd)
{
	int		line_count;
	char	*current_line;

	line_count = 0;
	current_line = get_next_line(fd);
	while (current_line)
	{
		line_count++;
		free(current_line);
		current_line = get_next_line(fd);
	}
	return (line_count);
}

/**
 * ft_read_lines - Read all lines from file into array
 *
 * Allocates memory and reads specified number of lines, removes newlines
 */
static char	**ft_read_lines(int fd, int total_lines)
{
	char	**lines_array;
	char	*current_line;
	int		line_index;
	int		line_length;

	lines_array = malloc(sizeof(char *) * (total_lines + 1));
	if (!lines_array)
		return (NULL);
	line_index = 0;
	current_line = get_next_line(fd);
	while (current_line && line_index < total_lines)
	{
		line_length = ft_strlen(current_line);
		if (line_length > 0 && current_line[line_length - 1] == '\n')
			current_line[line_length - 1] = '\0';
		lines_array[line_index] = current_line;
		line_index++;
		current_line = get_next_line(fd);
	}
	lines_array[line_index] = NULL;
	return (lines_array);
}

/**
 * ft_open_and_read - Open file and read all content into memory
 *
 * Handles file operations: open, count lines, reopen, read all lines
 */
static int	ft_open_and_read(char *filename, t_data *data)
{
	int	fd;
	int	total_lines;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (ft_printf_error(ERR_OPEN_FILE), ERROR);
	total_lines = ft_count_lines(fd);
	close(fd);
	if (total_lines == 0)
		return (ft_printf_error(ERR_EMPTY_FILE), ERROR);
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (ft_printf_error(ERR_OPEN_FILE_2ND), ERROR);
	data->map = ft_read_lines(fd, total_lines);
	close(fd);
	if (!data->map)
		return (ft_printf_error(ERR_ALLOC), ERROR);
	return (SUCCESS);
}

/**
 * ft_parse - Parse and validate .cub file
 *
 * Entry point for parsing. Checks argument count, file extension (.cub), and performs parsing
 */
int	ft_parse(int argc, char **argv, t_data *data)
{
	if (argc != 2)
		return (ft_printf_error(ERR_ARG_COUNT), ERROR);
	if (ft_check_extension(argv[1]) == ERROR)
		return (ft_printf_error(ERR_EXTENSION), ERROR);
	if (ft_open_and_read(argv[1], data) == ERROR)
		return (ERROR);
	if (ft_parse_params(data) == ERROR)
		return (ERROR);
	if (ft_parse_map(data) == ERROR)
		return (ERROR);
	return (SUCCESS);
}
