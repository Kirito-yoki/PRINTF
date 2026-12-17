#include "ft_printf.h"

int	ft_puthex_lower(unsigned long n)
{
	ssize_t	i;
	ssize_t	ret;
	char	*hex;

	i = 0;
	hex = "0123456789abcdef";
	if (n >= 16)
	{
		ret = ft_puthex_lower(n / 16);
		if (ret == -1)
			return (-1);
		i += ret;
	}
	ret = ft_putchar(hex[n % 16]);
	if (ret == -1)
		return (-1);
	i += ret;
	return (i);
}

int	ft_puthex_upper(unsigned long n)
{
	ssize_t	i;
	ssize_t	ret;
	char	*hex;

	hex = "0123456789ABCDEF";
	i = 0;
	if (n >= 16)
	{
		ret = ft_puthex_upper(n / 16);
		if (ret == -1)
			return (-1);
		i += ret;
	}
	ret = ft_putchar(hex[n % 16]);
	if (ret == -1)
		return (-1);
	i += ret;
	return (i);
}

int	ft_putptr(unsigned long addr)
{
	ssize_t	i;
	ssize_t	ret;

	i = 0;
	if (!addr)
		return (ft_putstr("(nil)"));
	ret = ft_putstr("0x");
	if (ret == -1)
		return (-1);
	i += ret;
	ret = ft_puthex_lower(addr);
	if (ret == -1)
		return (-1);
	i += ret;
	return (i);
}