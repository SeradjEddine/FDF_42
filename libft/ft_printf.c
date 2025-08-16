/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mfekhar <mfekhar@student.42vienna.com      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 17:37:34 by mfekhar           #+#    #+#             */
/*   Updated: 2025/05/15 19:02:24 by mfekhar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	print_nbr(long nb, int base, char spec)
{
	size_t	count;
	char	c;
	char	*symbols;

	if (spec == 'X')
		symbols = "0123456789ABCDEF";
	else
		symbols = "0123456789abcdef";
	count = 0;
	if (spec == 'p' && nb != 0)
		count += write (1, "0x", 2);
	else if (spec == 'p' && nb == 0)
		return (count += write (1, "(nil)", 5));
	if (spec == 'p')
		spec = 0;
	if (nb < 0)
	{
		count += write (1, "-", 1);
		nb = -nb;
	}
	if (nb >= base)
		count += print_nbr(nb / base, base, spec);
	c = symbols[nb % base];
	count += write (1, &c, 1);
	return (count);
}

static int	print_str(unsigned char *str)
{
	size_t	i;

	if (!str)
		return (write (1, "(null)", 6));
	i = 0;
	while (str[i])
		i ++;
	return (write (1, str, i));
}

static int	print_char(char c)
{
	return (write (1, &c, 1));
}

static int	handle_specifier(char c, va_list args, int *count)
{
	if (c == 'c')
		*count += print_char((char)va_arg(args, int));
	else if (c == 's')
		*count += print_str ((unsigned char *)(va_arg(args, char *)));
	else if (c == 'i' || c == 'd')
		*count += print_nbr ((long)(va_arg (args, int)), 10, c);
	else if (c == 'x' || c == 'X')
		*count += print_nbr ((long)(va_arg (args, unsigned int)), 16, c);
	else if (c == 'p')
		*count += print_nbr ((unsigned long)(va_arg (args, void *)), 16, c);
	else if (c == 'u')
		*count += print_nbr (va_arg (args, unsigned int), 10, c);
	else if (c == '%')
		*count += write (1, "%", 1);
	else
		return (0);
	return (1);
}

int	ft_printf(const char *format_s, ...)
{
	va_list	args;
	char	*str;
	int		byte_count;
	size_t	i;

	if (!format_s)
		return (-1);
	i = 0;
	str = (char *)format_s;
	va_start (args, format_s);
	byte_count = 0;
	while (str[i])
	{
		if (str[i] == '%')
		{
			i ++;
			if (!(handle_specifier (str[i++], args, &byte_count)))
				return (-1);
		}
		else
			byte_count += write (1, &str[i++], 1);
	}
	va_end (args);
	return (byte_count);
}
