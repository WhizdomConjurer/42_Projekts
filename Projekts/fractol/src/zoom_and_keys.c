/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zoom_and_keys.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/25 10:52:57 by reriebsc          #+#    #+#             */
/*   Updated: 2025/05/25 13:51:08 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../fractol.h"

static void	ft_position_zoom(t_fractol *fractol, double zoom_factor)
{
	double	mouse_x;
	double	mouse_y;
	int		x;
	int		y;

	x = 0;
	y = 0;
	mlx_get_mouse_pos(fractol->mlx, &x, &y);
	mouse_x = fractol->min_x + ((double)x / WIDTH) * (fractol->max_x
			- fractol->min_x);
	mouse_y = fractol->min_y + ((double)y / HEIGHT) * (fractol->max_y
			- fractol->min_y);
	fractol->min_x = mouse_x + (fractol->min_x - mouse_x) * zoom_factor;
	fractol->max_x = mouse_x + (fractol->max_x - mouse_x) * zoom_factor;
	fractol->min_y = mouse_y + (fractol->min_y - mouse_y) * zoom_factor;
	fractol->max_y = mouse_y + (fractol->max_y - mouse_y) * zoom_factor;
}

void	ft_func_scroll(double xdelta, double ydelta, void *param)
{
	t_fractol	*fractol;
	double		zoom_factor;

	(void)xdelta;
	fractol = (t_fractol *)param;
	if (ydelta > 0)
		zoom_factor = 1.1;
	else
		zoom_factor = 0.9;
	ft_position_zoom(fractol, zoom_factor);
	ft_draw_fractol(fractol);
}

void	ft_key_func(mlx_key_data_t mkd, void *param)
{
	t_fractol	*f;
	double		delta;

	f = (t_fractol *)param;
	delta = (f->max_x - f->min_x) / 20.0;
	if (mkd.action != MLX_PRESS)
		return ;
	if (mkd.key == MLX_KEY_ESCAPE)
	{
		mlx_terminate(f->mlx);
		exit(0);
	}
	else if (mkd.key == MLX_KEY_UP)
		f->offset_y -= delta;
	else if (mkd.key == MLX_KEY_DOWN)
		f->offset_y += delta;
	else if (mkd.key == MLX_KEY_LEFT)
		f->offset_x -= delta;
	else if (mkd.key == MLX_KEY_RIGHT)
		f->offset_x += delta;
	else if (mkd.key == MLX_KEY_SPACE)
		f->color_shift += 3;
	ft_draw_fractol(f);
}
