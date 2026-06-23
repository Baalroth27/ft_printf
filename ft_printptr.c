/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printptr.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilbozhek <ilbozhek@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/21 18:34:29 by ilbozhek          #+#    #+#             */
/*   Updated: 2026/05/21 19:15:48 by ilbozhek         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int  ft_countptr(unsigned long long ptr)
{
    int ret;

    ret = 0;
    while (ptr)
    {
        ptr /= 16;
        ret++;
    }
    return (ret);
}
static void ft_splitptr(unsigned long long ptr)
{
    if (ptr >= 16)
    {
        ft_splitptr(ptr / 16);
        ft_splitptr(ptr % 16);
    }
    else 
    {
        if (ptr < 10)
            ft_putchar('0' + ptr);
        else
            ft_putchar('a' + (ptr - 10));
    }
}
int ft_printptr(unsigned long long ptr)
{
    int ret;
    
    ret = 0;
    if (ptr == 0)
        ret += ft_putstr("(nil)");
    else
    {
        ret += ft_putstr("0x");
        ft_splitptr(ptr);
        ret += ft_countptr(ptr);
    }
    return (ret);
}