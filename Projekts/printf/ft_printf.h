/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/24 08:39:59 by reriebsc          #+#    #+#             */
/*   Updated: 2025/03/24 08:46:43 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_printfdata
{
	int				count;
	int				pos;
	va_list			args;
	const char		*str;
}					t_printfdata;

int		ft_printf(const char *str, ...);
void	ft_putchar(t_printfdata *data);
void	ft_putchar_dtct(char c, t_printfdata *data);
void	ft_prozess(t_printfdata *data);
void	ft_putstr(const char *str, t_printfdata *data);
void	ft_putnbr(long number, t_printfdata *data);
void	ft_puthexa(unsigned long int n, t_printfdata *data);
void	ft_putptr(void *ptr, t_printfdata *data);

#endif