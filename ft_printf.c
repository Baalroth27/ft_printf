/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilbozhek <ilbozhek@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/20 16:28:08 by ilbozhek          #+#    #+#             */
/*   Updated: 2026/06/16 18:19:40 by ilbozhek         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int ft_vprintf(const char param, va_list *args)
{
    int ret;

    ret = 0;
    if (param == 'c')
        ret += ft_putchar(va_arg(*args, int));
    else if (param == 's')
        ret += ft_putstr((va_arg(*args, char *)));
    else if (param == 'p')
        ret += ft_printptr((uintptr_t)va_arg(*args, void *));
    else if ((param == 'd') || (param == 'i'))
        ret += ft_putnbr(va_arg(*args, int));
    else if (param == 'u')
        ret += ft_putunbr(va_arg(*args, unsigned int));
    else if ((param == 'x') || (param == 'X'))
        ret += ft_printhex(va_arg(*args, unsigned int), param);
    else if (param == '%')
        ret += ft_putchar('%');
    else if (param)
    {
            ret += ft_putchar('%');
            ret += ft_putchar(param);
    }
    return (ret);
}

int ft_printf(const char *format, ...)
{
    va_list args;
    int ret;
    int i;
    
    i = 0;
    ret = 0;
    if (format == NULL)
        return (0);
    va_start(args, format);
    while (format[i])
    {
        if (format[i] == '%')
            ret += ft_vprintf(format[++i], &args);
        else
            ret += ft_putchar(format[i]);
        if (!format[i])
            break ;
        i++;
    }
    va_end(args);
    return (ret);
}
