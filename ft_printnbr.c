/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printnbr.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilbozhek <ilbozhek@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/20 16:57:36 by ilbozhek          #+#    #+#             */
/*   Updated: 2026/06/16 19:03:46 by ilbozhek         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putunbr(unsigned int nbr)
{
	int	ret;

	ret = 0;
	if (nbr == 0)
		ret += ft_putchar('0');
	else
	{
		if ((nbr / 10) != 0)
			ft_putunbr(nbr / 10);
		ft_putchar((nbr % 10) + '0');
		while (nbr > 0)
		{
			nbr /= 10;
			ret++;
		}
	}
	return (ret);
}

int	ft_putnbr(int nbr)
{
	int	ret;

	ret = 0;
	if (nbr == 0)
		ret += ft_putchar('0');
	if (nbr == -2147483648)
	{
		ret += ft_putstr("-2147483648");
		return (ret);
	}
	if (nbr < 0)
	{
		ret += ft_putchar('-');
		nbr *= -1;
	}
	if (nbr > 0)
		ret += ft_putunbr((unsigned int) nbr);
	return (ret);
}
