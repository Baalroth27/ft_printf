/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilbozhek <ilbozhek@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/20 17:09:46 by ilbozhek          #+#    #+#             */
/*   Updated: 2026/06/16 18:19:20 by ilbozhek         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

/* Includes */
#include <stdarg.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdint.h>

/* Functions */
int	ft_putchar(int c);
int	ft_putstr(const char *s);
int	ft_putunbr(unsigned int nbr);
int	ft_putnbr(int nbr);
int ft_printhex(unsigned int nbr, char type);
int ft_printptr(unsigned long long ptr);
int ft_printf(const char *format, ...);

#endif
