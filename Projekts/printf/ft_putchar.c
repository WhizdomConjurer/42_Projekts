/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putchar.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/24 08:40:26 by reriebsc          #+#    #+#             */
/*   Updated: 2025/03/24 08:42:43 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	ft_putchar(t_printfdata *data)
{
	if (write(1, data->str + data->pos, 1) == -1)
	{
		data->count = -1;
		return ;
	}
	data->count++;
}

void	ft_putchar_dtct(char c, t_printfdata *data)
{
	if (write(1, &c, 1) == -1)
	{
		data->count = -1;
		return ;
	}
	data->count++;
}
