/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   untils.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/24 09:53:07 by reriebsc          #+#    #+#             */
/*   Updated: 2025/05/25 12:22:49 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../fractol.h"

void	ft_error(void)
{
	write(1,
		"  !!! INVALID PARAMETERS PROVIDED !!!  \n\n"
		"OPTIONS:\n"
		"---------------------------------------\n"
		"| \"-m\":                               |\n"
		"| Display the Mandelbrot fractal      |\n"
		"| e.g. \"-m\"                           |\n"
		"|                                     |\n"
		"| \"-j\":                               |\n"
		"| Display the Julia fractal           |\n"
		"| Requires 2 parameters               |\n"
		"| e.g. \"-j -0.835 -0.2321\"            |\n"
		"|                                     |\n"
		"| \"-p\":                               |\n"
		"| Displays the Phoenix fractal        |\n"
		"| e.g. \"-p\"                           |\n"
		"|                                     |\n"
		"| Display the Burning Ship fractal    |\n"
		"| e.g. \"-bs\"                          |\n"
		"---------------------------------------\n\n",
		732);
	exit(1);
}

float	ft_atof(const char *str)
{
	float	res;
	float	sign;
	int		i;
	float	f;

	res = 0.0f;
	sign = 1.0f;
	i = 0;
	f = 1.0f;
	while (str[i] == '\t' || str[i] == '\n' || str[i] == '\v'
		|| str[i] == '\f' || str[i] == '\r' || str[i] == ' ')
		++i;
	if (str[i] == '-' || str[i] == '+')
		sign = 1 - 2 * (str[i++] == '-');
	while (str[i] >= '0' && str[i] <= '9')
		res = res * 10.0f + (str[i++] - '0');
	if (str[i] == '.')
		++i;
	while (str[i] >= '0' && str[i] <= '9')
	{
		res = res * 10.0f + (str[i++] - '0');
		f *= 10.0f;
	}
	return (sign * res / f);
}
