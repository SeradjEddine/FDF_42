/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fdf_parser1.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mfekhar <mfekhar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 10:55:37 by mfekhar           #+#    #+#             */
/*   Updated: 2025/08/16 15:47:57 by mfekhar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf_parser.h"

static int	is_digits_only(char **strs)
{
	size_t	x;
	size_t	y;
	size_t	l;

	y = 0;
	while (strs[y] != NULL)
	{
		x = 0;
		l = ft_strlen (strs[y]);
		if ((strs[y][x] == '-' || strs[y][x] == '+') && x == 0 && l > 1)
			x = 1;
		while (x < l)
		{
			if (strs[y][x] < '0' || strs[y][x] > '9')
			{
				if (!ft_strnstr((const char *) strs[y], ",0x", l))
					return (0);
				else
					break ;
			}
			x ++;
		}
		y ++;
	}
	return (1);
}

static char	**read_map_into_lines(int fd)
{
	char	*map_joined;
	char	*line;
	char	*tmp;
	char	**split_lines;

	map_joined = ft_strdup("");
	if (!map_joined)
		return (NULL);
	line = get_next_line(fd);
	if (!line)
		return (free (map_joined), NULL);
	while (line)
	{
		tmp = ft_strjoin(map_joined, line);
		if (!tmp)
			return (free(line), free(map_joined), NULL);
		free(map_joined);
		map_joined = tmp;
		free(line);
		line = get_next_line(fd);
	}
	split_lines = ft_split(map_joined, '\n');
	free(map_joined);
	return (split_lines);
}

static char	***split_map(char **split_lines)
{
	char	***map_split;
	size_t	idx;

	idx = 0;
	while (split_lines[idx])
		idx++;
	map_split = ft_calloc(idx + 1, sizeof(char **));
	if (!map_split)
		return (NULL);
	idx = 0;
	while (split_lines[idx])
	{
		map_split[idx] = ft_split(split_lines[idx], ' ');
		if (!map_split[idx])
			return (ft_free_3d_arr(map_split), NULL);
		idx++;
	}
	map_split[idx] = NULL;
	return (map_split);
}

char	***parse_and_validate_map(int fd)
{
	size_t	idx_count [2];
	char	**map_lines;
	char	***map_split;

	map_lines = read_map_into_lines(fd);
	if (!map_lines)
		return (NULL);
	map_split = split_map(map_lines);
	ft_free_2d_arr(map_lines);
	if (!map_split)
		return (NULL);
	idx_count[0] = 0;
	while (map_split[idx_count[0]])
	{
		if (!is_digits_only(map_split[idx_count[0]++]))
			return (ft_free_3d_arr (map_split), NULL);
	}
	idx_count[1] = ft_wordcounter(map_split[0]);
	idx_count[0] = 1;
	while (map_split[idx_count[0]])
	{
		if (idx_count[1] != ft_wordcounter(map_split [idx_count[0]++]))
			return (ft_free_3d_arr (map_split), NULL);
	}
	return (map_split);
}
