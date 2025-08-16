/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fdf.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mfekhar <mfekhar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 10:55:31 by mfekhar           #+#    #+#             */
/*   Updated: 2025/08/16 15:24:12 by mfekhar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FDF_H
# define FDF_H

# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <fcntl.h>
# include <stddef.h>
# include <limits.h>
# include <mlx.h>
# include <math.h>
# include "libft/libft.h"
# include "mlx_utils/mlx_utils.h"
# include "gnl/get_next_line.h"
# include "fdf_parser/fdf_parser.h"

# define KEY_ESC 65307
# define CELL_SIZE 15
# define MARGIN_FACTOR 1.1
# define PRO_ANG 0.523599
# define HEIGHT_SCALE 8
# define TITLE "FDF"
# define LINE_COLOR 0xFFFFFF
# define C_LOW 0x1f77b4  // Blue
# define C_MID 0x2ca02c  // Green
# define C_HIGH 0xffffff // white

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

#endif
// flags to compile with : -Lmlx -lmlx -lX11 -lXext -lm
