/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils4.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amouhand <amouhand@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/21 21:54:41 by amouhand          #+#    #+#             */
/*   Updated: 2025/04/22 00:53:50 by amouhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

int	validate_internal_row(char **map, int i, int rows)
{
	int	j;
	int	len;

	j = 0;
	len = ft_strlen(map[i]);
	if (check_border_chars(map[i]))
		return (1);
	while (map[i][j])
	{
		if (!is_valid_char(map[i][j]))
			return (1);
		if (map[i][j] == ' ' && check_adjacent_spaces(map, i, j, rows))
			return (1);
		j++;
	}
	if (i > 0 && check_exposed_areas(map, i, i - 1, len))
		return (1);
	if (i < rows - 1 && check_exposed_areas(map, i, i + 1, len))
		return (1);
	return (0);
}

int	check_player_spawn(char **map)
{
	int	spawn_count;
	int	i;
	int	j;

	spawn_count = 0;
	i = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] == 'N' || map[i][j] == 'S' || map[i][j] == 'E'
				|| map[i][j] == 'W')
				spawn_count++;
			j++;
		}
		i++;
	}
	return (spawn_count != 1);
}

int	validate_map(char **map)
{
	int	i;
	int	rows;

	i = 0;
	if (!map || !map[0])
		return (1);
	while (map[i])
		i++;
	rows = i;
	if (validate_first_last_rows(map[0])
		|| validate_first_last_rows(map[rows - 1]))
		return (1);
	i = 1;
	while (i < rows - 1)
	{
		if (validate_internal_row(map, i, rows))
			return (1);
		i++;
	}
	if (check_player_spawn(map))
		return (1);
	return (0);
}

int	comma_check(char *line)
{
	int		i;
	int		j;
	char	**split;

	i = 1;
	split = further_split(line, "\t ");
	if (!split)
		return (1);
	if ((split[1] && split[1][0] == ',')
		|| (split[count_char_array(split) - 1]
		&& split[count_char_array(split) - 1][0] == ','))
		return (free_char_array(split), 1);
	while (line[i])
	{
		if (line[i] == ',')
		{
			j = i + 1;
			while (line[j] == ' ' || line[j] == '\t')
				j++;
			if (line[j] == ',')
				return (1);
		}
		i++;
	}
	return (free_char_array(split), 0);
}
