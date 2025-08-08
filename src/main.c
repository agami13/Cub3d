/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amouhand <amouhand@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 19:40:22 by amouhand          #+#    #+#             */
/*   Updated: 2025/04/24 10:13:58 by amouhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

int	set_textures(t_game *game)
{
	game->info.no_texture_data = calloc(1, sizeof * game->info.no_texture_data);
	game->info.so_texture_data = calloc(1, sizeof * game->info.so_texture_data);
	game->info.ea_texture_data = calloc(1, sizeof * game->info.ea_texture_data);
	game->info.we_texture_data = calloc(1, sizeof * game->info.we_texture_data);
	if (load_texture(game, game->info.no_texture_data, game->info.no_texture))
		return (1);
	if (load_texture(game, game->info.so_texture_data, game->info.so_texture))
		return (1);
	if (load_texture(game, game->info.ea_texture_data, game->info.ea_texture))
		return (1);
	if (load_texture(game, game->info.we_texture_data, game->info.we_texture))
		return (1);
	return (0);
}

t_texture	*texture_decide(t_game *game)
{
	if (game->ray.hitvert)
	{
		if (game->ray.rayangle < ((3 * PI) / 2) && game->ray.rayangle > PI / 2)
			return (game->info.ea_texture_data);
		return (game->info.we_texture_data);
	}
	if (game->ray.rayangle < PI && game->ray.rayangle > 0)
		return (game->info.so_texture_data);
	return (game->info.no_texture_data);
}

int	main(int ac, char **av)
{
	t_game	*game;

	game = get_game();
	if (ac != 2 || read_map(av[1]))
	{
		ft_putstr_fd("Error\nFailed to parse the map\n", 2);
		parsing_clean_exit(game, 1);
	}
	if (parse_map())
	{
		ft_putstr_fd("Error\nFailed to parse the map\n", 2);
		parsing_clean_exit(game, 1);
	}
	if (init_game(game))
	{
		ft_putstr_fd("Error\nFailed to initialize the game\n", 2);
		clean_exit(game, 1);
	}
	mlx_hook(game->win, 17, 0, clean_exit, game);
	mlx_hook(game->win, 02, (1L << 0), key_hook, game);
	mlx_hook(game->win, 03, (1L << 1), key_release, game);
	mlx_loop_hook(game->mlx, render_game, (void *)game);
	mlx_loop(game->mlx);
	return (0);
}
