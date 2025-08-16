/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mfekhar <mfekhar@student.42vienna.com      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/25 16:43:47 by mfekhar           #+#    #+#             */
/*   Updated: 2025/05/04 13:34:10 by mfekhar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strrchr(const char *str, int c)
{
	size_t	len;

	if (str == NULL)
		return (NULL);
	if (!*str && c)
		return (NULL);
	len = ft_strlen (str);
	len ++;
	while (len > 0)
	{
		if (str[len - 1] == (char) c)
			return ((char *)&str[len - 1]);
		len --;
	}
	return (NULL);
}
/*
int main (void)
{
	char *result;
	char *str;
	char c;

	str = "Q_tester string, super sus tho";
	c = 'Q';
	result = ft_strrchr( str, c);
	printf("%s\n", result);
}
*/
