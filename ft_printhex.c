/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printhex.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilbozhek <ilbozhek@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/04 18:20:41 by ilbozhek          #+#    #+#             */
/*   Updated: 2026/06/04 19:18:50 by ilbozhek         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "ft_printf.h"

static void ft_splithex(unsigned int nbr, char type)
{
    char    hex;
    
    hex = 'a';
    if (type >= 'A' && type <= 'Z')
        hex = 'A';
    if (nbr >= 16)
    {
        ft_splithex(nbr / 16, type);
        ft_splithex(nbr % 16, type);
    }
    else
    {
        if (nbr < 10)
            ft_putchar('0' + nbr);
        else
            ft_putchar(hex + (nbr - 10));
    }
}
static int ft_counthex(unsigned int nbr)
{
    int ret;

    ret = 0;
    while (nbr)
    {
        ret++;
        nbr = nbr / 16;
    }
    return (ret);
}
int ft_printhex(unsigned int nbr, char type)
{
    int ret;

    ret = 0;
    if (nbr == 0)
        ret += ft_putchar('0');
    else
    {
        ft_splithex(nbr, type);
        ret += ft_counthex(nbr);
    }
    return (ret);
}