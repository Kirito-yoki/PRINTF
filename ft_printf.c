#include "ft_printf.h"

int	ft_conversion(int c, va_list list)
{
	if (c == 'c')
		return (ft_putchar(va_arg(list, int)));
	else if (c == 's')
		return (ft_putstr(va_arg(list, char *)));
	else if (c == 'p')
		return (ft_putptr((unsigned long)va_arg(list, void *)));
	else if (c == 'd' || c == 'i')
		return (ft_putnbr(va_arg(list, int)));
	else if (c == 'u')
		return (ft_putunbr(va_arg(list, unsigned int)));
	else if (c == 'x')
		return (ft_puthex_lower(va_arg(list, unsigned int)));
	else if (c == 'X')
		return (ft_puthex_upper(va_arg(list, unsigned int)));
	else if (c == '%')
		return (ft_putchar('%'));
	else if (c == '\0')
		return (-1);
	else
	{
		if (ft_putchar('%') == -1 || ft_putchar(c) == -1)
			return (-1);
		return (2);
	}
}

int	ft_printf(const char *format, ...)
{
	va_list	list;
	ssize_t	i;
	ssize_t	ret;

	i = 0;
	if (!format)
		return (-1);
	va_start(list, format);
	while (*format)
	{
		if (*format != '%')
			ret = ft_putchar(*format);
		else
			ret = ft_conversion(*(++format), list);
		if (ret == -1)
		{
			va_end(list);
			return (-1);
		}
		i += ret;
		format++;
	}
	va_end(list);
	return (i);
}