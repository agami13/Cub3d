/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   further_split.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amouhand <amouhand@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/16 16:34:10 by amouhand          #+#    #+#             */
/*   Updated: 2025/04/20 23:34:54 by amouhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

int	is_charset(char c, char *charset)
{
	int	i;

	i = 0;
	while (charset[i])
	{
		if (c == charset[i])
			return (1);
		i++;
	}
	return (0);
}

static char	**alloc_split(int word_count)
{
	char	**res;

	res = malloc(sizeof(char *) * (word_count + 1));
	if (!res)
		return (NULL);
	res[word_count] = NULL;
	return (res);
}

static void	cleanup_split(char **res, int filled)
{
	while (filled--)
		free(res[filled]);
	free(res);
}

static int	populate_split(char **res, char *s, char *charset)
{
	int	i;
	int	j;
	int	idx;

	i = 0;
	idx = 0;
	while (s[i])
	{
		if (is_charset(s[i], charset))
			i++;
		else
		{
			j = i;
			while (s[i] && !is_charset(s[i], charset))
				i++;
			res[idx] = ft_substr(s, j, i - j);
			if (!res[idx])
			{
				cleanup_split(res, idx);
				return (0);
			}
			idx++;
		}
	}
	return (1);
}

char	**further_split(char *s, char *charset)
{
	int		words;
	char	**res;

	words = count_words(s, charset);
	res = alloc_split(words);
	if (!res)
		return (NULL);
	if (!populate_split(res, s, charset))
		return (NULL);
	return (res);
}
