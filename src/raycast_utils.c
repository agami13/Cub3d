/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouaoud <ybouaoud@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/20 17:42:31 by ybouaoud          #+#    #+#             */
/*   Updated: 2025/04/25 11:47:37 by ybouaoud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

int	pos_is_wall(double dx, double dy)
{
	int	x;
	int	y;

	if (dx < 0 || dy < 0)
		return (0);
	x = (int)(dx / TILE_SIZE_3D);
	y = (int)(dy / TILE_SIZE_3D);
	if (x < 0 || y < 0 || y >= get_game()->map.height
		|| x >= get_game()->map.width)
		return (0);
	if (get_game()->map.grid[y] && x <= (int)ft_strlen(get_game()->map.grid[y]))
		if (get_game()->map.grid[y][x] != '1')
			return (1);
	return (0);
}

int	direction_check(double angle, char c)
{
	if (c == 'x')
	{
		if (angle > 0 && angle < PI)
			return (1);
	}
	else if (c == 'y')
	{
		if (angle > (PI / 2) && angle < (3 * PI) / 2)
			return (1);
	}
	return (0);
}

int	view_check(double angle, double *inter, double *step, int is_horz)
{
	if (is_horz)
	{
		if (angle > 0 && angle < PI)
		{
			*inter += TILE_SIZE_3D;
			return (-1);
		}
		*step *= -1;
	}
	else
	{
		if (!(angle > PI / 2 && angle < 3 * PI / 2))
		{
			*inter += TILE_SIZE_3D;
			return (-1);
		}
		*step *= -1;
	}
	return (1);
}

double	update_angle(double angle)
{
	angle = remainder(angle, (PI * 2));
	if (angle < 0)
	{
		angle = (PI * 2) + angle;
	}
	return (angle);
}

double	calc_distance(double x1, double x2, double y1, double y2)
{
	return (sqrt(pow(x1 - x2, 2) + pow(y1 - y2, 2)));
}
