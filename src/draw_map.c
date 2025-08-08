/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amouhand <amouhand@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/20 17:48:34 by ybouaoud          #+#    #+#             */
/*   Updated: 2025/04/21 21:58:21 by amouhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

void	draw_wall(double WallTop, double WallBottom, int ray)
{
	int			py;
	int			px;
	int			pixel;
	int			y;
	t_texture	*texture;

	y = WallTop;
	texture = texture_decide(get_game());
	while (y < WallBottom)
	{
		py = (y - WallTop) * ((double)texture->height / (WallBottom - WallTop));
		px = get_x(get_game());
		pixel = texture_get_pixel(texture, px, py);
		ft_pixel_put(&get_game()->img_data, ray, y++, pixel);
	}
}

void	draw_ceiling(double WallTop, int ray)
{
	int	y;
	int	color;

	y = 0;
	color = get_game()->info.ceiling_color.r << 16
		| get_game()->info.ceiling_color.g << 8
		| get_game()->info.ceiling_color.b;
	while (y < WallTop)
	{
		ft_pixel_put(&get_game()->img_data, ray, y, color);
		y++;
	}
}

void	draw_floor(double WallBottom, int ray)
{
	int	y;
	int	color;

	color = get_game()->info.floor_color.r << 16
		| get_game()->info.floor_color.g << 8
		| get_game()->info.floor_color.b;
	y = WallBottom;
	while (y < WIN_HEIGHT)
	{
		ft_pixel_put(&get_game()->img_data, ray, y, color);
		y++;
	}
}
