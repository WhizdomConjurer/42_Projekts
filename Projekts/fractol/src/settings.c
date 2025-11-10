/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   settings.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/25 10:51:47 by reriebsc          #+#    #+#             */
/*   Updated: 2025/05/25 14:24:31 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../fractol.h"

static void	ft_julia_settings(t_fractol *fractol)
{
	fractol->set = 2;
	if (fractol->ac == 2)
	{
		fractol->julia_r = 0.355;
		fractol->julia_i = 0.355;
	}
	else if (fractol->ac == 4)
	{
		fractol->julia_r = ft_atof(fractol->av[2]);
		fractol->julia_i = ft_atof(fractol->av[3]);
	}
	else
		ft_error();
}

static void	ft_settings(t_fractol *fractol)
{
	if (!ft_strncmp(fractol->av[1], "-m", 2))
		fractol->set = 1;
	else if (!ft_strncmp(fractol->av[1], "-j", 2))
		ft_julia_settings(fractol);
	else if (!ft_strncmp(fractol->av[1], "-p", 2))
	{
		fractol->set = 3;
		fractol->phoenix_p = -0.5;
	}
	else if (!ft_strncmp(fractol->av[1], "-bs", 3))
		fractol->set = 4;
	else
		ft_error();
}

void	ft_init(t_fractol *fractol, int argc, char **argv)
{
	fractol->mlx = mlx_init(WIDTH, HEIGHT, "fract-ol", false);
	if (!fractol->mlx)
		exit(1);
	fractol->img = mlx_new_image(fractol->mlx, WIDTH, HEIGHT);
	if (!fractol->img)
	{
		mlx_terminate(fractol->mlx);
		exit(1);
	}
	fractol->ac = argc;
	fractol->av = argv;
	fractol->max_iter = 100;
	fractol->zoom = 1.0;
	fractol->zx = 0;
	fractol->zy = 0;
	fractol->offset_x = 0;
	fractol->offset_y = 0;
	fractol->min_x = -2.0;
	fractol->max_x = 1.0;
	fractol->min_y = -1.5;
	fractol->max_y = 1.5;
	fractol->color_shift = 0;
	ft_settings(fractol);
}
