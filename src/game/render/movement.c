/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 14:42:14 by lde-guil          #+#    #+#             */
/*   Updated: 2025/07/28 23:43:23 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"


void move_player(t_player *player)
{
    double speed;
    double cos_angle;
    double sin_angle;

    cos_angle = cos(player->angle);
    sin_angle = sin(player->angle);
    speed = 0.2;
    if (player->key_up)
    {
        player->x += cos_angle * speed;
        player->y += sin_angle * speed;
    }
    if (player->key_down)
    {
        player->x -= cos_angle * speed;
        player->y -= sin_angle * speed;
    }
    if (player->key_left)
    {
        player->x += sin_angle * speed;
        player->y -= cos_angle * speed;
    }
    if (player->key_right)
    {
        player->x -= sin_angle * speed;
        player->y += cos_angle * speed;
    }
    rotate_player(player);
}

void rotate_player(t_player *player)
{
    double rotation_speed;

    rotation_speed = 0.1;
    if (player->right_rotate)
        player->angle += rotation_speed;
    if (player->left_rotate)
        player->angle -= rotation_speed;
    if (player->angle > 2 * PI)
        player->angle = 0;
    if (player->angle < 0)
        player->angle = 2 * PI;
}
