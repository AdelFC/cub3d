/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_init_player.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/26 00:25:44 by afodil-c          #+#    #+#             */
/*   Updated: 2025/07/26 10:16:12 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	ft_set_player_angle(t_data *data, char position)
{
	if (position == 'N')
		data->player.angle = 3 * 3.14159265359 / 2;
	else if (position == 'S')
		data->player.angle = 3.14159265359 / 2;
	else if (position == 'E')
		data->player.angle = 0;
	else if (position == 'W')
		data->player.angle = 3.14159265359;
}

void	ft_init_player_position(t_data *data, char **lines, int start)
{
	int	i;
	int	j;

	i = start;
	while (lines[i])
	{
		j = 0;
		while (lines[i][j])
		{
			if (lines[i][j] == 'N' || lines[i][j] == 'S' ||
				lines[i][j] == 'E' || lines[i][j] == 'W')
			{
				data->player.x = j + 0.5;
				data->player.y = (i - start) + 0.5;
				ft_set_player_angle(data, lines[i][j]);
				return ;
			}
			j++;
		}
		i++;
	}
}
