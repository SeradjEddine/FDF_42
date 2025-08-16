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

void	plot(int *iy, int *ix, t_data *img, int *color)

{
	int	coleur;

	while (1)
	{
		coleur = color_lerp(color[0], color[1], (float)iy[7] / (float)iy[6]);
		my_mlx_pixel_put(img, ix[0], ix[1], coleur);
		if (ix[0] == ix[2] && ix[1] == ix[3])
			break ;
		iy[5] = 2 * iy[4];
		if (iy[5] > -iy[1])
		{
			iy[4] -= iy[1];
			ix[0] += iy[2];
		}
		if (iy[5] < iy[0])
		{
			iy[4] += iy[0];
			ix[1] += iy[3];
		}
		iy[7]++;
	}
}

static void	draw_line(int *ix, t_data *img, int *color)
{
	int	iy[8];
	int	back_up[4];
	int	idx;

	idx = 0;
	while (idx < 4)
	{
		back_up[idx] = ix[idx];
		idx ++;
	}
	init_iy(iy, ix);
	plot (iy, ix, img, color);
	idx = 0;
	while (idx < 4)
	{
		ix [idx] = back_up[idx];
		idx ++;
	}
}

static void	draw_h_lines(t_map map, t_point **points_2d,
		int *offsets, t_data *img)
{
	int	ix[4];
	int	color[2];
	int	idx;
	int	idy;

	idx = 0;
	while (idx < (int)map.height)
	{
		idy = 0;
		while (idy < (int)map.width - 1)
		{
			ix[0] = points_2d[idx][idy].x + offsets[0];
			ix[1] = points_2d[idx][idy].y + offsets[1];
			ix[2] = points_2d[idx][idy + 1].x + offsets[0];
			ix[3] = points_2d[idx][idy + 1].y + offsets[1];
			color[0] = points_2d[idx][idy].color;
			color[1] = points_2d[idx][idy + 1].color;
			draw_line(ix, img, color);
			idy ++;
		}
		idx++;
	}
}

static void	draw_v_lines(t_map map, t_point
**points_2d, int *offsets, t_data *img)
{
	int	ix[4];
	int	color[2];
	int	idx;
	int	idy;

	idx = 0;
	while (idx < (int)map.height - 1)
	{
		idy = 0;
		while (idy < (int)map.width)
		{
			ix[0] = points_2d[idx][idy].x + offsets[0];
			ix[1] = points_2d[idx][idy].y + offsets[1];
			ix[2] = points_2d[idx + 1][idy].x + offsets[0];
			ix[3] = points_2d[idx + 1][idy].y + offsets[1];
			color[0] = points_2d[idx][idy].color;
			color[1] = points_2d[idx + 1][idy].color;
			draw_line(ix, img, color);
			idy++;
		}
		idx++;
	}
}

void	display_wireframe(t_map map, t_point **map_proj,
		int *bounds, t_data *img)
{
	int	offsets[2];
	int	map_width_px;
	int	map_height_px;

	map_width_px = bounds[1] - bounds[0];
	map_height_px = bounds[3] - bounds[2];
	offsets[0] = -bounds[0] + (map_width_px * (MARGIN_FACTOR -1)) / 2;
	offsets[1] = -bounds[2] + (map_height_px * (MARGIN_FACTOR -1)) / 2;
	draw_h_lines(map, map_proj, offsets, img);
	draw_v_lines(map, map_proj, offsets, img);
}
