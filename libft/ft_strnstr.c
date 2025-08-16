/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mfekhar <mfekhar@student.42vienna.com      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/25 15:08:27 by mfekhar           #+#    #+#             */
/*   Updated: 2025/05/04 13:39:04 by mfekhar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strnstr(const char *str, const char *substr, size_t len)
{
	size_t	n_len;
	size_t	h_len;
	size_t	y;

	if (str == NULL || substr == NULL)
		return (NULL);
	if (!*substr)
		return ((char *)str);
	n_len = ft_strlen(substr);
	h_len = ft_strlen(str);
	if (n_len > len || n_len > h_len)
		return (NULL);
	y = 0;
	while ((y <= (len - n_len)) && (y <= (h_len - n_len)))
	{
		if (ft_strncmp(&str[y], substr, n_len) == 0)
			return ((char *)&str[y]);
		y ++;
	}
	return (NULL);
}
