/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_V2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 09:31:19 by reriebsc          #+#    #+#             */
/*   Updated: 2025/10/08 16:28:15 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/minirt.h"
#define RT_NOR_INIT_CAP 16

size_t	ft_strlen_s(const char *str)
{
	size_t	len;

	len = 0;
	while (str[len] != ' ' && str[len] != '\t' && str[len])
		len++;
	return (len);
}

int	rt_int_parse(char *str, int *num)
{
	if (!rt_float(str))
		return (1);
	*num = ft_atoi(str);
	return (0);
}
