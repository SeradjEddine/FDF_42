/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_utils.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mfekhar <mfekhar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 16:45:57 by mfekhar           #+#    #+#             */
/*   Updated: 2025/08/16 15:40:51 by mfekhar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MLX_UTILS_H
# define MLX_UTILS_H

# include "../fdf.h"

# ifndef T_MAP
#  define T_MAP

typedef struct s_map
{
	int		**map_arr;
	int		width;
	int		height;
}	t_map;
# endif

# ifndef T_POINT
#  define T_POINT

typedef struct s_point
{
	int	x;
	int	y;
	int	z;
	int	color;
}	t_point;
# endif

# ifndef T_DATA
#  define T_DATA

typedef struct s_data
{
	void	*img;
	char	*addr;
	int		bits_per_pixel;
	int		line_length;
	int		endian;
	int		width;
	int		height;
}	t_data;
# endif

# ifndef T_FDF
#  define T_FDF

typedef struct s_fdf
{
	t_map	map;
	t_point	**map_projected;
	t_data	img;
	void	*mlx_ptr;
	void	*win_ptr;
}	t_fdf;
# endif

int		init_img(t_fdf *fdf, int *bounds);
int		check_and_initialize(t_fdf *fdf, int *bounds, int fd);
int		color_lerp(int c0, int c1, double t);
void	cleanup_and_exit(const char *msg, t_fdf *fdf);
void	free_map_main(t_map *map);
void	free_projected(t_point ***proj, int height);
void	assign_vertex_colors(t_map map, t_point **points);
void	my_mlx_pixel_put(t_data *img, int x, int y, int color);
void	get_bounds(t_map map, t_point **points, int *bounds);
void	*init_window(void *mlx_ptr, t_map map, int *bounds);
void	init_iy(int *iy, int *ix);
void	display_wireframe(t_map map, t_point **map_projected,
			int *bounds, t_data *img);
t_point	**project_map(t_map map_3d);

#endif

// flags to compile with : -Lmlx -lmlx -lX11 -lXext -lm
