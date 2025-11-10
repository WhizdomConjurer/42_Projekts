/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color_functions.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 09:32:40 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/08 19:05:28 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef COLOR_FUNCTIONS_H
# define COLOR_FUNCTIONS_H
# include "../math/float_v2.h"
# include "../math/float_v4.h"
# include "utils.h"

typedef struct s_rt_obj	t_rt_obj;

typedef t_float_v4		(*t_rt_color_function)(
	const t_rt_obj *object, t_rt_ray ray);

t_float_v4	standard_color(const t_rt_obj *object, t_rt_ray ray);
t_float_v4	checkerboard(const t_rt_obj *object, t_rt_ray ray);
t_float_v4	mandelbrot(const t_rt_obj *object, t_rt_ray ray);
t_float_v4	noise_monochrome(const t_rt_obj *object, t_rt_ray ray);
t_float_v4	noise_rgb(const t_rt_obj *object, t_rt_ray ray);
t_float_v4	terrain_height(const t_rt_obj *object, t_rt_ray ray);

#endif