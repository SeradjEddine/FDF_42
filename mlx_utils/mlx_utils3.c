/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_mlx.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mfekhar <mfekhar@student.42vienna.com      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 16:45:57 by mfekhar           #+#    #+#             */
/*   Updated: 2025/07/02 16:16:25 by mfekhar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mlx_utils.h"

static int	rgb_pack(int r, int g, int b)
{
	if (r < 0)
		r = 0;
	else if (r > 255)
		r = 255;
	if (g < 0)
		g = 0;
	else if (g > 255)
		g = 255;
	if (b < 0)
		b = 0;
	else if (b > 255)
		b = 255;
	return ((r << 16) | (g << 8) | b);
}

int	color_lerp(int c0, int c1, double t)
{
	int	rgb0 [3];
	int	rgb1 [3];
	int	rgb [3];

	rgb0[0] = (c0 >> 16) & 0xFF;
	rgb0[1] = (c0 >> 8) & 0xFF;
	rgb0[2] = (c0 & 0xFF);
	rgb1[0] = (c1 >> 16) & 0xFF;
	rgb1[1] = (c1 >> 8) & 0xFF;
	rgb1[2] = (c1 & 0xFF);
	rgb [0] = (int)round(rgb0[0] + (rgb1[0] - rgb0[0]) * t);
	rgb [1] = (int)round(rgb0[1] + (rgb1[1] - rgb0[1]) * t);
	rgb [2] = (int)round(rgb0[2] + (rgb1[2] - rgb0[2]) * t);
	return (rgb_pack(rgb[0], rgb[1], rgb[2]));
}

static int	height_to_color(int z, int zmin, int zmax)
{
	double	t;

	if (zmax == zmin)
		return (rgb_pack(0x99, 0x99, 0x99));
	t = (z - zmin) / (double)(zmax - zmin);
	if (t < 0.0)
		t = 0.0;
	if (t > 1.0)
		t = 1.0;
	if (t < 0.5)
		return (color_lerp(C_LOW, C_MID, t * 2.0));
	return (color_lerp(C_MID, C_HIGH, (t - 0.5) * 2.0));
}

static void	*find_min_max_z(t_map map, int *zmin, int *zmax)
{
	int	r;
	int	c;

	*zmin = map.map_arr[0][0];
	*zmax = *zmin;
	r = 0;
	while (r < (int)map.height)
	{
		c = 0;
		while (c < (int)map.width)
		{
			if (map.map_arr[r][c] < *zmin)
				*zmin = map.map_arr[r][c];
			if (map.map_arr[r][c] > *zmax)
				*zmax = map.map_arr[r][c];
			c ++;
		}
		r ++;
	}
	return (0);
}

void	assign_vertex_colors(t_map map, t_point **points)
{
	int	r;
	int	c;
	int	zmin;
	int	zmax;

	find_min_max_z (map, &zmin, &zmax);
	r = 0;
	while (r < (int)map.height)
	{
		c = 0;
		while (c < (int)map.width)
		{
			points[r][c].color = height_to_color(points[r][c].z, zmin, zmax);
			c ++;
		}
		r ++;
	}
}
