/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mfekhar <mfekhar@student.42vienna.com      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 20:46:14 by mfekhar           #+#    #+#             */
/*   Updated: 2025/05/04 13:48:19 by mfekhar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_substr(char const *str, unsigned int start, size_t len)
{
	size_t	sublen;
	char	*substr;

	if (str == NULL)
		return (NULL);
	if (start >= ft_strlen(str))
		return (ft_strdup(""));
	sublen = ft_strlen(str + start);
	if (sublen > len)
		sublen = len;
	substr = ft_calloc((sublen + 1), sizeof(char));
	if (!substr)
		return (NULL);
	ft_strlcpy(substr, str + start, (sublen + 1));
	return (substr);
}
