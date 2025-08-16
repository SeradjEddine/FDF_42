/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mfekhar <mfekhar@student.42vienna.com      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/26 18:11:16 by mfekhar           #+#    #+#             */
/*   Updated: 2025/06/16 20:52:53 by mfekhar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static void	*ft_memcpy(void *dest, const void *src, size_t len)
{
	unsigned char	*p_src;
	unsigned char	*p_dest;

	p_src = (unsigned char *) src;
	p_dest = (unsigned char *) dest;
	while (len --)
		*p_dest ++ = *p_src ++;
	return (dest);
}

size_t	ft_strlen_gnl(char *str)
{
	size_t	len;

	if (!str)
		return (0);
	len = 0;
	while (str[len])
		len ++;
	return (len);
}

char	*ft_strchr_gnl(const char *s, int c)
{
	size_t	i;

	if (!s)
		return (NULL);
	i = 0;
	while (s[i])
	{
		if (s[i] == (char)c)
			return ((char *)s + i);
		i++;
	}
	return (NULL);
}

char	*ft_strjoin_gnl(char *str1, char *str2, ssize_t ret)
{
	size_t	totlen;
	size_t	s1len;
	size_t	s2len;
	char	*totstr;

	str2[ret] = '\0';
	s1len = ft_strlen_gnl(str1);
	s2len = ft_strlen_gnl(str2);
	totlen = s1len + s2len;
	totstr = malloc((totlen + 1));
	if (!totstr)
		return (NULL);
	ft_memcpy(totstr, str1, s1len);
	ft_memcpy(totstr + s1len, str2, s2len);
	totstr[totlen] = '\0';
	return (totstr);
}

char	*ft_substr_gnl(char *str, unsigned int start, size_t len)
{
	size_t	sublen;
	char	*substr;

	if (str == NULL)
		return (NULL);
	if (start >= ft_strlen_gnl(str))
	{
		substr = malloc (1);
		if (!substr)
			return (NULL);
		substr [0] = '\0';
		return (substr);
	}
	sublen = ft_strlen_gnl(str + start);
	if (sublen > len)
		sublen = len;
	substr = malloc(sublen + 1);
	if (!substr)
		return (NULL);
	ft_memcpy(substr, str + start, sublen);
	substr[sublen] = '\0';
	return (substr);
}
