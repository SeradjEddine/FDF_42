/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libft.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mfekhar <mfekhar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 09:53:17 by mfekhar           #+#    #+#             */
/*   Updated: 2025/08/16 15:23:32 by mfekhar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIBFT_H
# define LIBFT_H

# include <stddef.h>  // for size_t, NULL
# include <unistd.h>  // for write
# include <stdlib.h>  // for malloc, free, calloc, realloc
# include <limits.h>	// for SIZE_MAX, INT_MAX, INT_MIN
# include <stdint.h>	// for uint32_t, int64_t, which are used for SIZE_MAX

// Memory functions
void	*ft_memcpy(void *dest, const void *src, size_t len);
void	ft_bzero(void *s, size_t len);
void	*ft_calloc(size_t nmem, size_t size);

// String functions
size_t	ft_strlen(const char *str);
size_t	ft_wordcounter(char **str);
void	ft_free_2d_arr(char **split);
void	ft_free_3d_arr(char ***str);
char	*ft_strdup(const char *src);
char	*ft_strjoin(const char *str1, const char *str2);
size_t	ft_strlcpy(char *dst, const char *src, size_t dstsize);
char	*ft_strnstr(const char *str, const char *substr, size_t len);
int		ft_strncmp(const char *s1, const char *s2, size_t n);
char	*ft_strrchr(const char *str, int c);
int		ft_printf(const char *format_s, ...);

// Conversion functions
int		ft_atoi(const char *str, int *num);

// Split function
char	**ft_split(char const *str, char c);

#endif
