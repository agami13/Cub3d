/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amouhand <amouhand@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/20 23:25:23 by amouhand          #+#    #+#             */
/*   Updated: 2025/04/21 00:08:16 by amouhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

int	count_words(char *s, char *charset)
{
	int	count;
	int	i;

	count = 0;
	i = 0;
	while (s[i])
	{
		if (is_charset(s[i], charset))
			i++;
		else
		{
			count++;
			while (s[i] && !is_charset(s[i], charset))
				i++;
		}
	}
	return (count);
}

void	file_config(char *file, int direction)
{
	t_game	*game;

	game = get_game();
	if (direction == NORTH)
		game->info.no_texture = ft_strdup(file);
	else if (direction == SOUTH)
		game->info.so_texture = ft_strdup(file);
	else if (direction == WEST)
		game->info.we_texture = ft_strdup(file);
	else
		game->info.ea_texture = ft_strdup(file);
}

int	color_config(char **rgb, int type)
{
	t_game	*game;
	int		i;

	i = 0;
	game = get_game();
	while (rgb[++i])
	{
		if (!is_rgb(rgb[i]))
			return (1);
	}
	if (type == FLOOR)
	{
		game->info.floor_color.r = ft_atoi(rgb[1]);
		game->info.floor_color.g = ft_atoi(rgb[2]);
		game->info.floor_color.b = ft_atoi(rgb[3]);
	}
	else
	{
		game->info.ceiling_color.r = ft_atoi(rgb[1]);
		game->info.ceiling_color.g = ft_atoi(rgb[2]);
		game->info.ceiling_color.b = ft_atoi(rgb[3]);
	}
	return (0);
}

int	is_rgb(char *str)
{
	int	i;
	int	num;

	if (!str || !*str)
		return (0);
	i = 0;
	while (str[i] && (str[i] == ' ' || str[i] == '\t'))
		i++;
	if (str[i] == '+')
		i++;
	else if (str[i] == '-')
		return (0);
	if (!ft_isdigit(str[i]))
		return (0);
	while (str[i] && ft_isdigit(str[i]))
		i++;
	while (str[i] && (str[i] == ' ' || str[i] == '\t'))
		i++;
	if (str[i])
		return (0);
	num = ft_atoi(str);
	if (num < 0 || num > 255)
		return (0);
	return (1);
}

int	copy_data(char **lines, int *j)
{
	int	i;
	int	ret;
	int	arr[6];

	ft_bzero(arr, sizeof(int) * 6);
	i = 0;
	while (lines[i])
	{
		if (lines[i][0] == '\n' || is_empty_line(lines[i]))
		{
			i++;
			continue ;
		}
		ret = handle_config_line(lines[i], arr);
		if (ret == 2)
			break ;
		else if (ret)
			return (1);
		i++;
	}
	*j = i;
	return (check_config_counts(arr));
}
