/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amouhand <amouhand@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/21 00:05:27 by amouhand          #+#    #+#             */
/*   Updated: 2025/04/22 00:36:40 by amouhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

static void	init_player_info(t_player *player)
{
	player->turndir = 0;
	player->walkdir = 0;
}

static t_point	compute_player_pos(int row, int col)
{
	t_point	pt;

	pt.x = col * TILE_SIZE_3D + (TILE_SIZE_3D / 2);
	pt.y = row * TILE_SIZE_3D + (TILE_SIZE_3D / 2);
	return (pt);
}

static double	dir_to_angle(char dir)
{
	if (dir == 'N')
		return ((3 * PI) / 2);
	if (dir == 'S')
		return (PI / 2);
	if (dir == 'W')
		return (PI);
	return (0.0);
}

void	set_player(char **map)
{
	int			row;
	int			col;
	char		dir;
	t_player	*player_info;

	player_info = &get_game()->player;
	init_player_info(player_info);
	row = 0;
	while (map[row])
	{
		col = 0;
		while (map[row][col])
		{
			dir = map[row][col];
			if (ft_strchr("NSEW", dir))
			{
				player_info->pos = compute_player_pos(row, col);
				player_info->angle = dir_to_angle(dir);
				return ;
			}
			col++;
		}
		row++;
	}
}

int	handle_config_line(char *line, int *arr)
{
	char	**split;
	int		ret;

	split = further_split(line, "\t ,");
	if (!split)
		return (1);
	ret = validate_configs(split, arr, split[0], line);
	free_char_array(split);
	return (ret);
}
