/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amouhand <amouhand@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/21 23:49:53 by amouhand          #+#    #+#             */
/*   Updated: 2025/04/21 23:55:33 by amouhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

void	parsing_clean_exit(t_game *game, int ret)
{
	if (game->map.grid)
		free_char_array(game->map.grid);
	free_texture_paths(&game->info);
	destroy_texture_images(game->mlx, &game->info);
	free_texture_structs(&game->info);
	if (game->info.file_lines)
		free_char_array(game->info.file_lines);
	exit(ret);
}
