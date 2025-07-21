/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/27 23:45:38 by afodil-c          #+#    #+#             */
/*   Updated: 2025/07/20 23:54:13 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// int	main(int argc, char **argv)
// {
// 	t_data	data;

// 	if ((ft_parse(argc, argv, &data) == ERROR))
// 		return (ERROR);
// 	return (SUCCESS);
// }

int	main(int argc, char **argv)
{
	t_data	data;
	int		i;

	ft_memset(&data, 0, sizeof(t_data));
	if (ft_parse(argc, argv, &data) == ERROR)
		return (ERROR);

	ft_printf("NO: %s\n", data.texture_no);
	ft_printf("SO: %s\n", data.texture_so);
	ft_printf("WE: %s\n", data.texture_we);
	ft_printf("EA: %s\n", data.texture_ea);
	ft_printf("Floor: %d\n", data.color_floor);
	ft_printf("Ceiling: %d\n", data.color_ceiling);
	i = 0;
	while (data.map && data.map[i])
	{
		ft_printf("%s", data.map[i]);
		i++;
	}

	// Free textures
	free(data.texture_no);
	free(data.texture_so);
	free(data.texture_we);
	free(data.texture_ea);

	// Free map
	i = 0;
	while (data.map && data.map[i])
	{
		free(data.map[i]);
		i++;
	}
	free(data.map);

	return (SUCCESS);
}
