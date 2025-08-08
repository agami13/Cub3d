/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validating_map.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amouhand <amouhand@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/17 12:16:30 by amouhand          #+#    #+#             */
/*   Updated: 2025/04/21 21:53:49 by amouhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

int	is_valid_char(char c)
{
	return (c == '1' || c == '0' || c == ' ' || c == 'N' || c == 'S' || c == 'E'
		|| c == 'W');
}

int	validate_first_last_rows(char *row)
{
	int	i;

	i = 0;
	while (row[i] == ' ')
		i++;
	while (row[i])
	{
		if (row[i] != '1' && row[i] != ' ')
			return (1);
		i++;
	}
	return (0);
}

int	check_border_chars(char *row)
{
	int	first;
	int	last;

	first = 0;
	last = ft_strlen(row) - 1;
	while (row[first] == ' ')
		first++;
	while (last >= 0 && row[last] == ' ')
		last--;
	return (row[first] != '1' || row[last] != '1');
}

int	check_adjacent_spaces(char **map, int i, int j, int rows)
{
	if (j > 0 && map[i][j - 1] != '1' && map[i][j - 1] != ' ')
		return (1);
	if (map[i][j + 1] && map[i][j + 1] != '1' && map[i][j + 1] != ' ')
		return (1);
	if (i > 0 && (size_t)j < ft_strlen(map[i - 1]) && map[i - 1][j] != '1'
		&& map[i - 1][j] != ' ')
		return (1);
	if (i < rows - 1 && (size_t)j < ft_strlen(map[i + 1])
		&& map[i + 1][j] != '1' && map[i + 1][j] != ' ')
		return (1);
	return (0);
}

int	check_exposed_areas(char **map, int curr_row, int other_row, int curr_len)
{
	int	j;
	int	other_len;

	other_len = ft_strlen(map[other_row]);
	if (curr_len > other_len)
	{
		j = other_len;
		while (j < curr_len)
		{
			if (map[curr_row][j] != '1' && map[curr_row][j] != ' ')
				return (1);
			j++;
		}
	}
	return (0);
}
