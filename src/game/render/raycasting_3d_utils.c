/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_3d_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 12:31:15 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/09 17:49:25 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * init_ray_calc - Initialize ray calculation structure
 *
 * Sets up ray position, direction, and step size for raycasting
 */
void	init_ray_calc(t_ray_calc *ray, t_data *data, double angle)
{
	double	step_size;

	ray->x = data->player.x;
	ray->y = data->player.y;
	ray->prev_x = ray->x;
	ray->prev_y = ray->y;
	step_size = RAYCAST_STEP;
	ray->dx = cos(angle) * step_size;
	ray->dy = sin(angle) * step_size;
}
