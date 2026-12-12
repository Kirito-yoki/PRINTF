/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: airzane <airzane@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 18:45:57 by airzane           #+#    #+#             */
/*   Updated: 2026/12/12 18:45:58 by airzane          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putchar(char c)
{
	return (write(1, &c, 1));
}

int	ft_putstr(char *s)
{
	int	i;

	if (!s)
		return (write(1, "(null)", 6));
	i = 0;
	while (s[i])
		i++;
	return (write(1, s, i));
}

int	ft_putnbr_base(unsigned long long n, char *base)
{
	unsigned long long	len;
	int					count;
	int					ret;

	len = 0;
	while (base[len])
		len++;
	count = 0;
	if (n >= len)
	{
		count = ft_putnbr_base(n / len, base);
		if (count == -1)
			return (-1);
	}
	ret = ft_putchar(base[n % len]);
	if (ret == -1)
		return (-1);
	return (count + ret);
}

int	ft_putnbr(int n)
{
	long long	nb;
	int			count;
	int			ret;

	nb = n;
	count = 0;
	if (nb < 0)
	{
		if (ft_putchar('-') == -1)
			return (-1);
		count = 1;
		nb = -nb;
	}
	ret = ft_putnbr_base(nb, DEC);
	if (ret == -1)
		return (-1);
	return (count + ret);
}

int	ft_putptr(void *p)
{
	int	ret;

	if (!p)
		return (ft_putstr("(nil)"));
	if (write(1, "0x", 2) == -1)
		return (-1);
	ret = ft_putnbr_base((unsigned long long)p, HEX_LOW);
	if (ret == -1)
		return (-1);
	return (ret + 2);
}
