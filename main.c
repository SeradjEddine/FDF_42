/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mfekhar <mfekhar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/16 08:26:32 by mfekhar           #+#    #+#             */
/*   Updated: 2025/08/16 15:41:27 by mfekhar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

static int	key_hook(int keycode, void *param)
{
	t_fdf	*fdf;

	fdf = (t_fdf *)param;
	if (!fdf)
		return (0);
	if (keycode == KEY_ESC)
	{
		cleanup_and_exit(NULL, fdf);
		exit(0);
	}
	return (0);
}

static int	close_hook(void *param)
{
	t_fdf	*fdf;

	fdf = (t_fdf *)param;
	if (fdf)
		cleanup_and_exit(NULL, fdf);
	exit(0);
	return (0);
}

int	parse_file_name(char *file_name)
{
	char	*pnt_ptr;

	pnt_ptr = ft_strrchr (file_name, '.');
	if (!pnt_ptr)
		return (0);
	if (file_name[0] == '.' || *(pnt_ptr - 1) == '/')
		return (0);
	if (ft_strncmp(pnt_ptr, ".fdf", 4) != 0)
		return (0);
	if (pnt_ptr[4] != '\0')
		return (0);
	return (1);
}

int	main(int ac, char **av)
{
	int		fd;
	t_fdf	fdf;
	int		bounds[4];

	if (ac != 2)
		return (1);
	if (!parse_file_name(av[1]))
		return (1);
	fd = open(av[1], O_RDONLY);
	if (fd == -1)
		return (cleanup_and_exit("cannot open file", NULL), 1);
	ft_bzero(&fdf, sizeof(t_fdf));
	if (check_and_initialize(&fdf, bounds, fd))
		return (1);
	if (init_img(&fdf, bounds))
		return (1);
	display_wireframe(fdf.map, fdf.map_projected, bounds, &fdf.img);
	mlx_put_image_to_window(fdf.mlx_ptr, fdf.win_ptr, fdf.img.img, 0, 0);
	free_map_main(&fdf.map);
	free_projected(&fdf.map_projected, fdf.map.height);
	mlx_key_hook(fdf.win_ptr, key_hook, &fdf);
	mlx_hook(fdf.win_ptr, 17, 0, close_hook, &fdf);
	mlx_loop(fdf.mlx_ptr);
	return (0);
}
