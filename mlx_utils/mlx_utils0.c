/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_utils0.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mfekhar <mfekhar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 16:45:57 by mfekhar           #+#    #+#             */
/*   Updated: 2025/08/16 15:42:08 by mfekhar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mlx_utils.h"

int	init_img(t_fdf *fdf, int *bounds)
{
	int	img_w;
	int	img_h;

	img_w = (int)((bounds[1] - bounds[0] + 1) * MARGIN_FACTOR);
	img_h = (int)((bounds[3] - bounds[2] + 1) * MARGIN_FACTOR);
	if (img_w <= 0)
		img_w = 1;
	if (img_h <= 0)
		img_h = 1;
	fdf->img.img = mlx_new_image(fdf->mlx_ptr, img_w, img_h);
	if (!fdf->img.img)
		return (cleanup_and_exit("mlx_new_image failed", fdf), 1);
	fdf->img.width = img_w;
	fdf->img.height = img_h;
	fdf->img.addr = mlx_get_data_addr(fdf->img.img,
			&fdf->img.bits_per_pixel, &fdf->img.line_length, &fdf->img.endian);
	if (!fdf->img.addr)
		return (cleanup_and_exit("mlx_get_data_addr failed", fdf), 1);
	return (0);
}

int	check_and_initialize(t_fdf *fdf, int *bounds, int fd)
{
	char	***input_map;

	input_map = parse_and_validate_map(fd);
	close(fd);
	if (!input_map)
		return (cleanup_and_exit("init_map failed", NULL), 1);
	fdf->map = init_map(input_map);
	ft_free_3d_arr(input_map);
	if (!fdf->map.map_arr)
		return (cleanup_and_exit("init_map failed", fdf), 1);
	fdf->map_projected = project_map(fdf->map);
	if (!fdf->map_projected)
		return (cleanup_and_exit("project_map failed", fdf), 1);
	assign_vertex_colors(fdf->map, fdf->map_projected);
	get_bounds(fdf->map, fdf->map_projected, bounds);
	fdf->mlx_ptr = mlx_init();
	if (!fdf->mlx_ptr)
		return (cleanup_and_exit("mlx_init failed", fdf), 1);
	fdf->win_ptr = init_window(fdf->mlx_ptr, fdf->map, bounds);
	if (!fdf->win_ptr)
		return (cleanup_and_exit("init_window failed", fdf), 1);
	return (0);
}

void	free_map_main(t_map *map)
{
	int	i;

	if (!map || !map->map_arr)
		return ;
	i = 0;
	while (i < map->height)
		free(map->map_arr[i++]);
	free(map->map_arr);
	map->map_arr = NULL;
}

void	free_projected(t_point ***pproj, int height)
{
	int		i;
	t_point	**proj;

	if (!pproj || !*pproj)
		return ;
	proj = *pproj;
	i = 0;
	while (i < height)
		free(proj[i++]);
	free(proj);
	*pproj = NULL;
}

void	cleanup_and_exit(const char *msg, t_fdf *fdf)
{
	if (msg)
		ft_printf("Error: %s\n", msg);
	if (!fdf)
		return ;
	if (fdf->map_projected)
		free_projected(&fdf->map_projected, fdf->map.height);
	if (fdf->map.map_arr)
		free_map_main(&fdf->map);
	if (fdf->mlx_ptr)
	{
		if (fdf->img.img)
		{
			mlx_destroy_image(fdf->mlx_ptr, fdf->img.img);
			fdf->img.img = NULL;
			fdf->img.addr = NULL;
		}
		if (fdf->win_ptr)
		{
			mlx_destroy_window(fdf->mlx_ptr, fdf->win_ptr);
			fdf->win_ptr = NULL;
		}
		mlx_destroy_display(fdf->mlx_ptr);
		free(fdf->mlx_ptr);
		fdf->mlx_ptr = NULL;
	}
}
