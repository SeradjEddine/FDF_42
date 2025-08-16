/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fdf_parser.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mfekhar <mfekhar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 10:55:31 by mfekhar           #+#    #+#             */
/*   Updated: 2025/08/13 10:55:32 by mfekhar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FDF_PARSER_H
# define FDF_PARSER_H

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

char	***parse_and_validate_map(int fd);
t_map	init_map(char ***map_c);
void	free_split(char ***map);

#endif
