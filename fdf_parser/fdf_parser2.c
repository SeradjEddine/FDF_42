/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fdf_parser2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mfekhar <mfekhar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 10:55:41 by mfekhar           #+#    #+#             */
/*   Updated: 2025/08/16 09:24:52 by mfekhar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf_parser.h"

static void	free_int_map_rows(int **map, size_t rows)
{
	size_t	idx;

	idx = 0;
	if (!map)
		return ;
	while (idx < rows)
		free(map[idx++]);
	free(map);
}

static int	ft_atoi_fdf(const char *str, int *num)
{
	int		i;
	int		sign;
	long	tmp;

	sign = 1;
	tmp = 0;
	i = 0;
	if (str == NULL)
		return (*num = 0, 1);
	while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		i ++;
	}
	while (str[i] > 47 && str[i] < 58)
	{
		tmp = tmp * 10 + (str[i] - 48);
		if (tmp > INT_MAX || (tmp * sign) < INT_MIN)
			return (0);
		i ++;
	}
	return (*num = (tmp * sign), 1);
}

static int	*atoification(char **strs)
{
	size_t	idx;
	size_t	count;
	int		num;
	int		*arr;

	count = 0;
	num = 0;
	while (strs[count])
		count ++;
	arr = malloc (sizeof (int) * count);
	if (!arr)
		return (NULL);
	idx = 0;
	while (idx < count)
	{
		if (!ft_atoi_fdf (strs[idx], &num))
			return (free(arr), NULL);
		arr [idx] = (int)num;
		idx ++;
	}
	return (arr);
}

t_map	init_map(char ***map_c)
{
	int		**map_arr;
	int		idx;
	t_map	map;

	map.map_arr = NULL;
	map.height = 0;
	while (map_c[map.height])
		map.height ++;
	map.width = 0;
	while (map_c[0][map.width])
		map.width ++;
	map_arr = malloc ((sizeof(int **) * map.height));
	if (!map_arr)
		return (map);
	idx = 0;
	while (idx < map.height)
	{
		map_arr [idx] = atoification(map_c[idx]);
		if (!map_arr[idx])
			return (free_int_map_rows(map_arr, idx), map);
		idx ++;
	}
	map.map_arr = map_arr;
	return (map);
}
