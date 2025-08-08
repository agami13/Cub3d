/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amouhand <amouhand@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/17 17:03:14 by amouhand          #+#    #+#             */
/*   Updated: 2025/04/24 10:26:46 by amouhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

void	free_texture_paths(t_moreinfo *info)
{
	if (info->no_texture)
		free(info->no_texture);
	if (info->so_texture)
		free(info->so_texture);
	if (info->we_texture)
		free(info->we_texture);
	if (info->ea_texture)
		free(info->ea_texture);
}

void	destroy_texture_images(void *mlx, t_moreinfo *info)
{
	if (info->no_texture_data && info->no_texture_data->img)
		mlx_destroy_image(mlx, info->no_texture_data->img);
	if (info->so_texture_data && info->so_texture_data->img)
		mlx_destroy_image(mlx, info->so_texture_data->img);
	if (info->ea_texture_data && info->ea_texture_data->img)
		mlx_destroy_image(mlx, info->ea_texture_data->img);
	if (info->we_texture_data && info->we_texture_data->img)
		mlx_destroy_image(mlx, info->we_texture_data->img);
}

void	free_texture_structs(t_moreinfo *info)
{
	if (info->no_texture_data)
		free(info->no_texture_data);
	if (info->so_texture_data)
		free(info->so_texture_data);
	if (info->ea_texture_data)
		free(info->ea_texture_data);
	if (info->we_texture_data)
		free(info->we_texture_data);
}

void	teardown_mlx(t_game *game)
{
	if (game->win)
		mlx_destroy_window(game->mlx, game->win);
	if (game->img_data.img)
		mlx_destroy_image(game->mlx, game->img_data.img);
	if (game->mlx)
		mlx_destroy_display(game->mlx);
	mlx_loop_end(game->mlx);
	if (game->mlx)
		free(game->mlx);
	if (game->color_buffer)
		free(game->color_buffer);
}

int	clean_exit(t_game *game, int ret)
{
	if (game->map.grid)
		free_char_array(game->map.grid);
	free_texture_paths(&game->info);
	destroy_texture_images(game->mlx, &game->info);
	free_texture_structs(&game->info);
	if (game->info.file_lines)
		free_char_array(game->info.file_lines);
	teardown_mlx(game);
	exit(ret);
}
