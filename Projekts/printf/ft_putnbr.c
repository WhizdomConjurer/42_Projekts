/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/24 08:41:17 by reriebsc          #+#    #+#             */
/*   Updated: 2025/03/24 08:42:34 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	ft_putnbr(long number, t_printfdata *data)
{
	int	count;

	count = 0;
	if (data->count == -1)
		return ;
	if (number < 0)
	{
		ft_putchar_dtct('-', data);
		if (data->count == -1)
			return ;
		ft_putnbr(-number, data);
	}
	else if (number < 10)
	{
		ft_putchar_dtct(number + '0', data);
		if (data->count == -1)
			return ;
	}
	else
	{
		ft_putnbr(number / 10, data);
		ft_putnbr(number % 10, data);
	}
}
