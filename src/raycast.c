/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouaoud <ybouaoud@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/22 02:23:18 by amouhand          #+#    #+#             */
/*   Updated: 2025/04/25 11:47:19 by ybouaoud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

int	render_game(void *param)
{
	t_game	*game;

	game = (t_game *)param;
	if (game->img_data.img)
		mlx_destroy_image(game->mlx, game->img_data.img);
	game->img_data.img = mlx_new_image(game->mlx, WIN_WIDTH, WIN_HEIGHT);
	if (!game->img_data.img)
		clean_exit(game, 1);
	game->img_data.addr = mlx_get_data_addr(game->img_data.img,
			&game->img_data.bits_per_pixel, &game->img_data.line_length,
			&game->img_data.endian);
	if (!game->img_data.addr)
		exit(1);
	movement_handler(game);
	cast_rays();
	mlx_put_image_to_window(game->mlx, game->win, game->img_data.img, 0, 0);
	return (0);
}

void	creat_3d_projection(t_game *game, int ray)
{
	double	wall_height;
	double	wall_top;
	double	wall_bottom;

	game->ray.dist *= cos(game->ray.rayangle - game->player.angle);
	wall_height = (TILE_SIZE_3D / game->ray.dist)
		* (WIN_WIDTH / 2) / tan(FOV_RAD
			/ 2);
	wall_top = (WIN_HEIGHT / 2) - (wall_height / 2);
	wall_bottom = (WIN_HEIGHT / 2) + (wall_height / 2);
	draw_ceiling(wall_top, ray);
	draw_wall(wall_top, wall_bottom, ray);
	draw_floor(wall_bottom, ray);
}

double	get_vert(t_game *game, double ray)
{
	double	x;
	double	y;
	double	x_intercept;
	double	y_intercept;
	int		pixel;

	x = TILE_SIZE_3D;
	y = TILE_SIZE_3D * tan(ray);
	x_intercept = floor(game->player.pos.x / TILE_SIZE_3D) * TILE_SIZE_3D;
	pixel = view_check(ray, &x_intercept, &x, 0);
	y_intercept = game->player.pos.y + (x_intercept - game->player.pos.x)
		* tan(ray);
	if ((direction_check(ray, 'x') && y < 0) || (!direction_check(ray, 'x')
			&& y > 0))
		y *= -1;
	while (pos_is_wall(x_intercept - pixel, y_intercept))
	{
		x_intercept += x;
		y_intercept += y;
	}
	game->ray.wallhitx = x_intercept;
	game->ray.wallhity = y_intercept;
	return (calc_distance(x_intercept, game->player.pos.x,
			y_intercept, game->player.pos.y));
}

double	get_horz(t_game *game, double ray)
{
	double	x;
	double	y;
	double	x_intercept;
	double	y_intercept;
	int		pixel;

	y = TILE_SIZE_3D;
	x = TILE_SIZE_3D / tan(ray);
	y_intercept = floor(game->player.pos.y / TILE_SIZE_3D) * TILE_SIZE_3D;
	pixel = view_check(ray, &y_intercept, &y, 1);
	x_intercept = game->player.pos.x + (y_intercept - game->player.pos.y)
		/ tan(ray);
	if ((direction_check(ray, 'y') && x > 0) || (!direction_check(ray, 'y')
			&& x < 0))
		x *= -1;
	while (pos_is_wall(x_intercept, y_intercept - pixel))
	{
		x_intercept += x;
		y_intercept += y;
	}
	game->ray.wallhitx = x_intercept;
	game->ray.wallhity = y_intercept;
	return (calc_distance(x_intercept, game->player.pos.x,
			y_intercept, game->player.pos.y));
}

void	cast_rays(void)
{
	t_game	*game;
	int		strip_id;

	game = get_game();
	strip_id = 0;
	game->ray.rayangle = update_angle(game->player.angle - (FOV_RAD / 2));
	while (strip_id < WIN_WIDTH)
	{
		if (get_horz(game, game->ray.rayangle) < get_vert(game,
				game->ray.rayangle))
		{
			game->ray.dist = get_horz(game, game->ray.rayangle);
			game->ray.hitvert = 0;
		}
		else
		{
			game->ray.dist = get_vert(game, game->ray.rayangle);
			game->ray.hitvert = 1;
		}
		creat_3d_projection(game, strip_id);
		strip_id++;
		game->ray.rayangle = update_angle(game->ray.rayangle + (FOV_RAD
					/ (WIN_WIDTH)));
	}
}
