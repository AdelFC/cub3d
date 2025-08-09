/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 16:34:22 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/10 01:08:16 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * rotate_player - Handle left/right rotation
 */
void	rotate_player(t_player *player)
{
	double	rotation_speed;

	rotation_speed = ROTATION_SPEED;
	if (player->right_rotate)
		player->angle += rotation_speed;
	if (player->left_rotate)
		player->angle -= rotation_speed;
	if (player->angle > 2 * PI)
		player->angle = 0;
	if (player->angle < 0)
		player->angle = 2 * PI;
}
