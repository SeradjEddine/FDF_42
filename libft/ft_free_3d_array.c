/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_free_3d_array.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mfekhar <mfekhar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 17:27:59 by mfekhar           #+#    #+#             */
/*   Updated: 2025/08/16 14:51:57 by mfekhar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_free_3d_arr(char ***str)
{
	size_t	idx;
	size_t	idy;

	if (!str)
		return ;
	idx = 0;
	while (str[idx])
	{
		if (str[idx])
		{
			idy = 0;
			while (str[idx][idy])
				free(str[idx][idy++]);
			free (str[idx]);
		}
		idx ++;
	}
	free (str);
}
