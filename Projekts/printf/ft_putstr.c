/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putstr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/24 08:42:19 by reriebsc          #+#    #+#             */
/*   Updated: 2025/03/24 08:42:24 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	ft_putstr(const char *str, t_printfdata *data)
{
	int	x;

	if (data->count == -1)
		return ;
	x = 0;
	while (str[x] != '\0' && str != NULL)
	{
		ft_putchar_dtct(str[x], data);
		if (data->count == -1)
			return ;
		x++;
	}
	return ;
}
