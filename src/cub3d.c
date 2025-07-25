/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/27 23:45:38 by afodil-c          #+#    #+#             */
/*   Updated: 2025/07/21 16:04:44 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	main(int argc, char **argv)
{
	t_data	data;

	data = (t_data){0};
	if (ft_parse(argc, argv, &data) == ERROR)
		return (ERROR);
	if (ft_init_mlx(&data) == ERROR)
	{
		ft_clean_exit(&data);
		return (ERROR);
	}
	ft_setup_hooks(&data);
	ft_render_frame(&data);
	mlx_loop(data.mlx);
	return (SUCCESS);
}
