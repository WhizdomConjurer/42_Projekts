/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/25 10:42:07 by reriebsc          #+#    #+#             */
/*   Updated: 2025/05/25 14:12:19 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../fractol.h"

static uint32_t	ft_color_prozess(t_fractol *fractol)
{
	if (fractol->set == 1)
		return (ft_get_color_mandelbrot(fractol));
	else if (fractol->set == 2)
		return (ft_get_color_julia(fractol));
	else if (fractol->set == 3)
		return (ft_get_color_phoenix(fractol));
	else
		return (ft_get_color_burningship(fractol));
}

//static uint32_t	ft_get_color(t_fractol *fractol)
//{
//	double	angle;
//	int		r;
//	int		g;
//	int		b;
//	float	gradient;
//
//	if (fractol->iter == fractol->max_iter)
//		return (0x000000FF);
//	gradient = 0.2;
//	angle = gradient * fractol->iter + 0.2;
//	r = (int)(128 + 127 * sin(angle));
//	g = (int)(64 + 64 * sin(angle + 2.0));
//	b = (int)(192 + 63 * sin(angle + 4.0));
//	return ((r << 24) | (g << 16) | (b << 8) | 0xFF);
//}

void	ft_draw_fractol(t_fractol *fractol)
{
	int		x;
	int		y;
	double	x_mapped;
	double	y_mapped;

	x = 0;
	while (x < WIDTH)
	{
		y = 0;
		while (y < HEIGHT)
		{
			x_mapped = (fractol->min_x + (x * (fractol->max_x - fractol->min_x))
					/ WIDTH) / fractol->zoom + fractol->offset_x;
			y_mapped = (fractol->min_y + (y * (fractol->max_y - fractol->min_y))
					/ HEIGHT) / fractol->zoom + fractol->offset_y;
			ft_fractol_calculate(x_mapped, y_mapped, fractol);
			mlx_put_pixel(fractol->img, x, y, ft_color_prozess(fractol));
			++y;
		}
		++x;
	}
}
