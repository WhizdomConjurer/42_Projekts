/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putptr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/24 08:41:36 by reriebsc          #+#    #+#             */
/*   Updated: 2025/03/24 08:42:29 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	ft_putptr(void *ptr, t_printfdata *data)
{
	unsigned long int	p;

	if (data->count == -1)
		return ;
	p = (unsigned long int)ptr;
	ft_putchar_dtct('0', data);
	if (data->count == -1)
		return ;
	ft_putchar_dtct('x', data);
	ft_puthexa(p, data);
}
