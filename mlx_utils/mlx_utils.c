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

void	init_iy(int *iy, int *ix)
{
	iy[0] = ix[2] - ix[0];
	if (iy[0] < 0)
		iy[0] *= -1;
	iy[1] = ix[3] - ix[1];
	if (iy[1] < 0)
		iy[1] *= -1;
	iy[2] = 1;
	if (!(ix[0] < ix[2]))
		iy[2] = -1;
	iy[3] = 1;
	if (!(ix[1] < ix[3]))
		iy[3] = -1;
	iy[4] = iy[0] - iy[1];
	iy[6] = iy[0];
	if (iy[1] > iy[6])
		iy[6] = iy[1];
	if (iy[6] == 0)
		iy[6] = 1;
	iy[7] = 0;
}

void	my_mlx_pixel_put(t_data *img, int x, int y, int color)
{
	char	*dst;

	dst = img->addr + (y * img->line_length + x * (img->bits_per_pixel / 8));
	*(unsigned int *)dst = (unsigned int)color;
}

void	get_bounds(t_map map, t_point **points, int *bounds)
{
	int	i;
	int	j;

	bounds[0] = points[0][0].x;
	bounds[1] = points[0][0].x;
	bounds[2] = points[0][0].y;
	bounds[3] = points[0][0].y;
	i = 0;
	while (i < map.height)
	{
		j = 0;
		while (j < map.width)
		{
			if (points[i][j].x < bounds[0])
				bounds[0] = points[i][j].x;
			if (points[i][j].x > bounds[1])
				bounds[1] = points[i][j].x;
			if (points[i][j].y < bounds[2])
				bounds[2] = points[i][j].y;
			if (points[i][j].y > bounds[3])
				bounds[3] = points[i][j].y;
			j++;
		}
		i++;
	}
}

t_point	**project_map(t_map map_3d)
{
	t_point	**ps;
	int		xyz[3];

	ps = malloc(map_3d.height * sizeof(t_point *));
	if (!ps)
		return (NULL);
	xyz[0] = 0;
	while (xyz[0] < map_3d.height)
	{
		ps[xyz[0]] = malloc(map_3d.width * sizeof(t_point));
		if (!ps[xyz[0]])
			return (NULL);
		xyz[1] = 0;
		while (xyz[1] < map_3d.width)
		{
			xyz[2] = map_3d.map_arr[xyz[0]][xyz[1]];
			ps[xyz[0]][xyz[1]].x = (xyz[1] - xyz[0]) * cos(PRO_ANG) * CELL_SIZE;
			ps[xyz[0]][xyz[1]].y = (xyz[1] + xyz[0]) * sin(PRO_ANG) * CELL_SIZE
				- (xyz[2] * HEIGHT_SCALE);
			ps[xyz[0]][xyz[1]].z = xyz[2];
			xyz[1]++;
		}
		xyz[0]++;
	}
	return (ps);
}

void	*init_window(void *mlx_ptr, t_map map, int *bounds)
{
	int		win_width;
	int		win_height;
	void	*win_ptr;

	(void) map ;
	win_width = ((bounds[1] - bounds[0] + 1) * MARGIN_FACTOR);
	win_height = ((bounds[3] - bounds[2] + 1) * MARGIN_FACTOR);
	win_ptr = mlx_new_window(mlx_ptr, win_width, win_height, TITLE);
	if (!win_ptr)
		return (NULL);
	return (win_ptr);
}
