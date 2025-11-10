/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calculations.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/25 10:41:14 by reriebsc          #+#    #+#             */
/*   Updated: 2025/05/25 12:22:12 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../fractol.h"

int	ft_mandelbrot_calculate(double x, double y, t_fractol *fractol)
{
	int		i;
	double	zx_temp;

	i = 0;
	fractol->zx = 0;
	fractol->zy = 0;
	while (i < fractol->max_iter)
	{
		zx_temp = fractol->zx * fractol->zx - fractol->zy * fractol->zy + x;
		fractol->zy = 2.0 * fractol->zx * fractol->zy + y;
		fractol->zx = zx_temp;
		if (fractol->zx * fractol->zx + fractol->zy * fractol->zy > 4)
			return (i);
		++i;
	}
	return (i);
}

int	ft_julia_calculate(double x, double y, t_fractol *fractol)
{
	int		i;
	double	zx_temp;

	i = 0;
	fractol->zx = -x;
	fractol->zy = y;
	while (i < fractol->max_iter)
	{
		zx_temp = fractol->zx * fractol->zx
			- fractol->zy * fractol->zy + fractol->julia_r;
		fractol->zy = 2.0 * fractol->zx * fractol->zy + fractol->julia_i;
		fractol->zx = zx_temp;
		if (fractol->zx * fractol->zx + fractol->zy * fractol->zy > 4)
			return (i);
		++i;
	}
	return (i);
}

int	ft_phoenix_calculate(double x, double y, t_fractol *fractol)
{
	int		i;
	double	prev_zx;
	double	prev_zy;
	double	new_zx;
	double	new_zy;

	fractol->zx = 0;
	fractol->zy = 0;
	prev_zx = 0;
	prev_zy = 0;
	i = 0;
	while (i < fractol->max_iter && (fractol->zx * fractol->zx
			+ fractol->zy * fractol->zy) <= 4.0)
	{
		new_zx = fractol->zx * fractol->zx - fractol->zy * fractol->zy
			+ x + fractol->phoenix_p * prev_zx;
		new_zy = 2.0 * fractol->zx * fractol->zy
			+ y + fractol->phoenix_p * prev_zy;
		prev_zx = fractol->zx;
		prev_zy = fractol->zy;
		fractol->zx = new_zx;
		fractol->zy = new_zy;
		++i;
	}
	return (i);
}

int	ft_burning_ship_calculate(double x, double y, t_fractol *fractol)
{
	int		i;
	double	x0;
	double	y0;

	i = 0;
	fractol->zx = x;
	fractol->zy = y;
	x = 0;
	y = 0;
	while (i < fractol->max_iter)
	{
		x0 = x * x - y * y + fractol->zx;
		y0 = 2.0 * fabs(x * y) + fractol->zy;
		x = fabs(x0);
		y = fabs(y0);
		if (x * x + y * y > 4)
		{
			return (i);
		}
		++i;
	}
	return (i);
}

void	ft_fractol_calculate(double mapped_x, double mapped_y,
	t_fractol *fractol)
{
	if (fractol->set == 1)
		fractol->iter = ft_mandelbrot_calculate(mapped_x, mapped_y, fractol);
	else if (fractol->set == 2)
		fractol->iter = ft_julia_calculate(mapped_x, mapped_y, fractol);
	else if (fractol->set == 3)
		fractol->iter = ft_phoenix_calculate(mapped_x, mapped_y, fractol);
	else if (fractol->set == 4)
		fractol->iter = ft_burning_ship_calculate(mapped_x, mapped_y, fractol);
}
