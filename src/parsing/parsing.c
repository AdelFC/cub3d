/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 16:42:55 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/08 18:38:02 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	ft_check_extension(char *filename)
{
	int	len;

	len = ft_strlen(filename);
	if (len < 5)
		return (ERROR);
	if (filename[len - 4] != '.' || filename[len - 3] != 'c'
		|| filename[len - 2] != 'u' || filename[len - 1] != 'b')
		return (ERROR);
	return (SUCCESS);
}

static int	ft_count_lines(int fd)
{
	int		count;
	char	*line;

	count = 0;
	line = get_next_line(fd);
	while (line)
	{
		count++;
		free(line);
		line = get_next_line(fd);
	}
	return (count);
}

static char	**ft_read_lines(int fd, int n_lines)
{
	char	**lines;
	char	*line;
	int		i;
	int		len;

	lines = malloc(sizeof(char *) * (n_lines + 1));
	if (!lines)
		return (NULL);
	i = 0;
	line = get_next_line(fd);
	while (line && i < n_lines)
	{
		len = ft_strlen(line);
		if (len > 0 && line[len - 1] == '\n')
			line[len - 1] = '\0';
		lines[i] = line;
		i++;
		line = get_next_line(fd);
	}
	lines[i] = NULL;
	return (lines);
}

static int	ft_open_and_read(char *filename, t_data *data)
{
	int	fd;
	int	n_lines;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (ft_printf_error(ERR_OPEN_FILE), ERROR);
	n_lines = ft_count_lines(fd);
	close(fd);
	if (n_lines == 0)
		return (ft_printf_error(ERR_EMPTY_FILE), ERROR);
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (ft_printf_error(ERR_OPEN_FILE_2ND), ERROR);
	data->map = ft_read_lines(fd, n_lines);
	close(fd);
	if (!data->map)
		return (ft_printf_error(ERR_ALLOC), ERROR);
	return (SUCCESS);
}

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
