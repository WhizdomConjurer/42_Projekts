/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractol.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/21 11:50:41 by reriebsc          #+#    #+#             */
/*   Updated: 2025/05/25 14:26:32 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FRACTOL_H
# define FRACTOL_H

# include "MLX42/include/MLX42/MLX42.h"
# include "libft_extend/libft.h"
# include <math.h>
# include <stdio.h>
# include <stdlib.h>

# define WIDTH 1280
# define HEIGHT 960

typedef struct s_fractol
{
	mlx_t		*mlx;
	mlx_image_t	*img;
	char		**av;
	int			ac;
	int			set;
	int			max_iter;
	int			iter;
	float		zoom;
	double		zx;
	double		zy;
	double		min_x;
	double		min_y;
	double		max_x;
	double		max_y;
	double		julia_r;
	double		julia_i;
	double		phoenix_p;
	double		offset_x;
	double		offset_y;
	uint32_t	color_shift;
}				t_fractol;

void		ft_error(void);
float		ft_atof(const char *str);
void		ft_key_func(mlx_key_data_t mkd, void *param);
void		ft_func_scroll(double xdelta, double ydelta, void *param);
void		ft_init(t_fractol *fractol, int argc, char **argv);
void		ft_draw_fractol(t_fractol *fractol);
void		ft_fractol_calculate(double mapped_x, double mapped_y,
				t_fractol *fractol);
uint32_t	ft_get_color_phoenix(t_fractol *fractol);
uint32_t	ft_get_color_burningship(t_fractol *fractol);
uint32_t	ft_get_color_julia(t_fractol *fractol);
uint32_t	ft_get_color_mandelbrot(t_fractol *fractol);

#endif