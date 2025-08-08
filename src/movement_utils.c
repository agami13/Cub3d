/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouaoud <ybouaoud@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/20 17:52:35 by ybouaoud          #+#    #+#             */
/*   Updated: 2025/05/01 15:56:21 by ybouaoud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

int	move_pos_is_wall(int x, int y)
{
	char	cell;

	if (x < 0 || y < 0 || y >= get_game()->map.height
		|| x >= get_game()->map.width)
		return (0);
	cell = get_game()->map.grid[y][x];
	if (cell == '0')
		return (1);
	if (cell == 'N' || cell == 'S' || cell == 'W' || cell == 'E')
		return (1);
	return (0);
}

void	update_rotation(t_player *player)
{
	if (player->turndir == TURN_LEFT)
		player->angle = update_angle(player->angle - ROTATION_SPEED);
	else if (player->turndir == TURN_RIGHT)
		player->angle = update_angle(player->angle + ROTATION_SPEED);
}

void	update_position(t_player *player, double *stepX, double *stepY)
{
	if (player->walkdir == MOVE_UP)
	{
		*stepX = cos(player->angle);
		*stepY = sin(player->angle);
	}
	else if (player->walkdir == MOVE_DOWN)
	{
		*stepX = -cos(player->angle);
		*stepY = -sin(player->angle);
	}
	else if (player->walkdir == MOVE_LEFT)
	{
		*stepX = sin(player->angle);
		*stepY = -cos(player->angle);
	}
	else if (player->walkdir == MOVE_RIGHT)
	{
		*stepX = -sin(player->angle);
		*stepY = cos(player->angle);
	}
}

void	init_for_update(double *stepx, double *stepy,
		double *new_x, double *new_y)
{
	double	temp_x;
	double	temp_y;

	temp_x = *new_x;
	temp_y = get_game()->player.pos.y;
	if (move_is_valid(temp_x, temp_y, *stepx, 0))
		get_game()->player.pos.x = temp_x;
	temp_x = get_game()->player.pos.x;
	temp_y = *new_y;
	if (move_is_valid(temp_x, temp_y, 0, *stepy))
		get_game()->player.pos.y = temp_y;
}

void	update_player_pos(t_player *player)
{
	double	stepx;
	double	stepy;
	double	new_x;
	double	new_y;

	stepx = 0;
	stepy = 0;
	update_position(player, &stepx, &stepy);
	if (player->walkdir == 0)
		return ;
	new_x = player->pos.x + stepx * PLAYER_SPEED;
	new_y = player->pos.y + stepy * PLAYER_SPEED;
	init_for_update(&stepx, &stepy, &new_x, &new_y);
}
