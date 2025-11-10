/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_puthexa.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/24 08:40:54 by reriebsc          #+#    #+#             */
/*   Updated: 2025/03/24 08:42:38 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	ft_puthexa(unsigned long int n, t_printfdata *data)
{
	if (data->count == -1)
		return ;
	if (n >= 16)
		ft_puthexa(n / 16, data);
	if (data->str[data->pos] == 'X')
	{
		if (data->count == -1)
			return ;
		ft_putchar_dtct("0123456789ABCDEF"[n % 16], data);
	}
	else
	{
		if (data->count == -1)
			return ;
		ft_putchar_dtct("0123456789abcdef"[n % 16], data);
	}
}
