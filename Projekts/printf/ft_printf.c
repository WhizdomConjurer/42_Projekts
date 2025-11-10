/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/24 08:39:26 by reriebsc          #+#    #+#             */
/*   Updated: 2025/03/24 08:42:49 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	ft_prozess(t_printfdata *data)
{
	const char	*str;

	if (data->str[data->pos] == 'c')
		ft_putchar_dtct(va_arg(data->args, int), data);
	else if (data->str[data->pos] == '%')
		ft_putchar_dtct('%', data);
	else if (data->str[data->pos] == 's')
	{
		str = va_arg(data->args, const char *);
		if (str != NULL)
			ft_putstr(str, data);
		if (str == NULL)
			ft_putstr("(null)", data);
	}
	else if (data->str[data->pos] == 'd' || data->str[data->pos] == 'i')
		ft_putnbr(va_arg(data->args, int), data);
	else if (data->str[data->pos] == 'u')
		ft_putnbr(va_arg(data->args, unsigned int), data);
	else if (data->str[data->pos] == 'x' || data->str[data->pos] == 'X')
		ft_puthexa(va_arg(data->args, unsigned int), data);
	else if (data->str[data->pos] == 'p')
		ft_putptr(va_arg(data->args, void *), data);
}

int	ft_printf(const char *str, ...)
{
	t_printfdata	data;

	data.count = 0;
	data.pos = 0;
	va_start(data.args, str);
	data.str = str;
	while (data.str[data.pos])
	{
		if (data.str[data.pos] == '%')
		{
			data.pos++;
			ft_prozess(&data);
		}
		else
			ft_putchar(&data);
		data.pos++;
		if (data.count == -1)
			break ;
	}
	va_end(data.args);
	return (data.count);
}
