/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amouhand <amouhand@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/16 16:40:20 by amouhand          #+#    #+#             */
/*   Updated: 2025/04/21 23:48:49 by amouhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

void	ft_pixel_put(t_img *img, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || x >= WIN_WIDTH || y < 0 || y >= WIN_HEIGHT)
		return ;
	dst = img->addr + (y * img->line_length + x * (img->bits_per_pixel / 8));
	*(unsigned int *)dst = color;
}

static int	compute_max_len(char **map)
{
	int	max_len;
	int	i;

	max_len = 0;
	i = 0;
	while (map[i])
	{
		if ((int)ft_strlen(map[i]) > max_len)
			max_len = ft_strlen(map[i]);
		i++;
	}
	return (max_len);
}

static void	pad_and_replace_line(char **line, int max_len)
{
	char	*tmp;
	int		len;
	int		j;

	j = 0;
	while ((*line)[j])
	{
		if ((*line)[j] == ' ')
			(*line)[j] = '1';
		j++;
	}
	len = ft_strlen(*line);
	while (len < max_len)
	{
		tmp = *line;
		*line = ft_strjoin(tmp, "1");
		free(tmp);
		if (!*line)
			clean_exit(get_game(), 1);
		len = ft_strlen(*line);
	}
}

void	map_reorganize(char **map)
{
	t_game	*game;
	int		max_len;
	int		i;

	game = get_game();
	max_len = compute_max_len(map);
	game->map.width = max_len;
	game->map.height = 0;
	i = 0;
	while (map[i])
	{
		pad_and_replace_line(&map[i], max_len);
		game->map.height++;
		i++;
	}
}

t_game	*get_game(void)
{
	static t_game	game;

	return (&game);
}
