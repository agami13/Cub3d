/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   more_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouaoud <ybouaoud@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 15:47:56 by ybouaoud          #+#    #+#             */
/*   Updated: 2025/05/01 15:48:23 by ybouaoud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

int	check_collision(double pos_x, double pos_y)
{
	int	map_x;
	int	map_y;

	map_x = floor(pos_x / TILE_SIZE_3D);
	map_y = floor(pos_y / TILE_SIZE_3D);
	return (move_pos_is_wall(map_x, map_y));
}

int	move_is_valid(double newx, double newy, double stepx, double stepy)
{
	int		cell_size;
	double	player_radius;

	cell_size = TILE_SIZE_3D;
	player_radius = cell_size * COLLISION_RADIUS;
	if (!check_collision(newx, newy))
		return (0);
	if (stepx > 0 && !check_collision(newx + player_radius, newy))
		return (0);
	if (stepx < 0 && !check_collision(newx - player_radius, newy))
		return (0);
	if (stepy > 0 && !check_collision(newx, newy + player_radius))
		return (0);
	if (stepy < 0 && !check_collision(newx, newy - player_radius))
		return (0);
	return (1);
}
