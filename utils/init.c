/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amouhand <amouhand@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 20:25:19 by amouhand          #+#    #+#             */
/*   Updated: 2025/05/02 21:04:18 by amouhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

int	init_game(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		return (1);
	game->win = mlx_new_window(game->mlx, WIN_WIDTH, WIN_HEIGHT, "Cub3D");
	if (!game->win)
		return (1);
	game->img_data.img = mlx_new_image(game->mlx, WIN_WIDTH, WIN_HEIGHT);
	game->color_buffer = malloc(sizeof(unsigned int) * WIN_WIDTH * WIN_HEIGHT);
	map_reorganize(game->map.grid);
	set_player(game->map.grid);
	if (set_textures(game))
		return (1);
	return (0);
}

int	is_empty_line(char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (line[i] != ' ' && line[i] != '\n' && line[i] != '\t')
			return (0);
		i++;
	}
	return (1);
}

static int	handle_texture(char **split, int *arr, int index, t_direction dir)
{
	arr[index] += 1;
	if (count_char_array(split) != 2)
		return (1);
	file_config(split[1], dir);
	return (0);
}

static int	handle_color(char **split, int *arr, int index, t_color_type type)
{
	arr[index] += 1;
	if (count_char_array(split) != 4)
		return (1);
	if (color_config(split, type))
		return (1);
	return (0);
}

int	validate_configs(char **split, int *arr, char *id, char *line)
{
	if (!ft_strcmp(id, "NO"))
		return (handle_texture(split, arr, 0, NORTH));
	else if (!ft_strcmp(id, "SO"))
		return (handle_texture(split, arr, 1, SOUTH));
	else if (!ft_strcmp(id, "WE"))
		return (handle_texture(split, arr, 2, WEST));
	else if (!ft_strcmp(id, "EA"))
		return (handle_texture(split, arr, 3, EAST));
	else if (!ft_strcmp(id, "F"))
	{
		if (comma_check(line))
			return (1);
		return (handle_color(split, arr, 4, FLOOR));
	}
	else if (!ft_strcmp(id, "C"))
	{
		if (comma_check(line))
			return (1);
		return (handle_color(split, arr, 5, CEILING));
	}
	return (2);
}
