/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amouhand <amouhand@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 21:01:09 by amouhand          #+#    #+#             */
/*   Updated: 2025/04/21 23:26:08 by amouhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

int	count_lines(char *file)
{
	int		fd;
	int		count;
	char	*line;

	count = 0;
	fd = open(file, O_RDONLY);
	if (fd < 0)
		return (-1);
	line = get_next_line(fd);
	while (line)
	{
		count++;
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (count);
}

static int	store_file_lines(int fd, char **file_lines)
{
	char	*line;
	int		i;
	int		len;
	char	*new_line;

	i = 0;
	line = get_next_line(fd);
	while (line)
	{
		len = ft_strlen(line);
		if (len > 0 && line[len - 1] == '\n')
			len--;
		new_line = malloc(len + 1);
		if (!new_line)
		{
			free(line);
			return (1);
		}
		ft_memcpy(new_line, line, len);
		new_line[len] = '\0';
		free(line);
		file_lines[i++] = new_line;
		line = get_next_line(fd);
	}
	return (file_lines[i] = NULL, 0);
}

int	read_map(char *file)
{
	int		line_count;
	char	**buf;
	int		fd;

	line_count = count_lines(file);
	if (line_count < 0)
		return (1);
	buf = malloc((line_count + 1) * sizeof(*buf));
	if (!buf)
		return (1);
	get_game()->info.file_lines = buf;
	fd = open(file, O_RDONLY);
	if (fd < 0)
		return (1);
	if (store_file_lines(fd, buf))
		return (close(fd), 1);
	close(fd);
	return (0);
}

int	parse_map(void)
{
	char	**lines;
	int		j;
	int		i;

	lines = get_game()->info.file_lines;
	if (copy_data(lines, &j))
		return (1);
	i = 0;
	get_game()->map.lines = count_char_array(lines) - j;
	get_game()->map.grid = (char **)malloc((get_game()->map.lines + 1)
		* sizeof(char *));
	while (lines[j])
	{
		get_game()->map.grid[i++] = ft_strdup(lines[j]);
		j++;
	}
	get_game()->map.grid[i] = NULL;
	if (validate_map(get_game()->map.grid))
		return (1);
	return (0);
}
