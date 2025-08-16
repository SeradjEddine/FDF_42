/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_free_2d_array.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mfekhar <mfekhar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 17:27:59 by mfekhar           #+#    #+#             */
/*   Updated: 2025/08/16 15:25:31 by mfekhar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_free_2d_arr(char **split)
{
	int	idx;

	idx = 0;
	if (!split)
		return ;
	while (split[idx])
	{
		free(split[idx]);
		idx ++;
	}
	free(split);
}
