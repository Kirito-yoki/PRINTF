/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: airzane <airzane@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 18:46:05 by airzane           #+#    #+#             */
/*   Updated: 2026/12/12 18:46:06 by airzane          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_unknown(char c)
{
	if (ft_putchar('%') == -1)
		return (-1);
	if (ft_putchar(c) == -1)
		return (-1);
	return (2);
}

static int	ft_convert(char c, va_list *args)
{
	if (c == 'c')
		return (ft_putchar(va_arg(*args, int)));
	if (c == 's')
		return (ft_putstr(va_arg(*args, char *)));
	if (c == 'p')
		return (ft_putptr(va_arg(*args, void *)));
	if (c == 'd' || c == 'i')
		return (ft_putnbr(va_arg(*args, int)));
	if (c == 'u')
		return (ft_putnbr_base(va_arg(*args, unsigned int), DEC));
	if (c == 'x')
		return (ft_putnbr_base(va_arg(*args, unsigned int), HEX_LOW));
	if (c == 'X')
		return (ft_putnbr_base(va_arg(*args, unsigned int), HEX_UP));
	if (c == '%')
		return (ft_putchar('%'));
	return (ft_unknown(c));
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		count;
	int		ret;

	if (!format)
		return (-1);
	va_start(args, format);
	count = 0;
	while (*format)
	{
		if (*format == '%' && *(format + 1))
			ret = ft_convert(*(++format), &args);
		else if (*format == '%')
			ret = -1;
		else
			ret = ft_putchar(*format);
		if (ret == -1)
		{
			va_end(args);
			return (-1);
		}
		count += ret;
		format++;
	}
	va_end(args);
	return (count);
}
