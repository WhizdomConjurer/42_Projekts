/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color_functions.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 09:37:45 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/05 19:27:23 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <math.h>
#include "color_functions.h"
#include "objects.h"
#include "sample.h"

t_float_v4	standard_color(const t_rt_obj *object, t_rt_ray ray)
{
	t_float_v4	color;

	color = (t_float_v4){object -> color.x, object -> color.y,
		object -> color.z, object -> mirror};
	if (object -> color_texture != NULL)
		color = float_v4_mul(color, rt_sample_color(object -> color_texture,
					rt_get_texture_position(object, ray.support)));
	return (color);
}

t_float_v4	checkerboard(const t_rt_obj *object, t_rt_ray ray)
{
	t_float_v2	texture_position;

	texture_position = rt_get_texture_position(object, ray.support);
	texture_position.x = fabs(floor(texture_position.x * 10));
	texture_position.y = fabs(floor(texture_position.y * 10));
	if ((uint32_t)(texture_position.x + texture_position.y) % 2 == 0)
		return ((t_float_v4){0, 0, 0, 0.5});
	else
		return ((t_float_v4){1, 1, 1, 0.5});
}

t_float_v4	mandelbrot(const t_rt_obj *object, t_rt_ray ray)
{
	t_float_v2	position;
	t_float_v2	result;
	uint32_t	iteration;
	float		middle;

	position = rt_get_texture_position(object, ray.support);
	position.y += 6;
	position.x /= 5;
	position.y /= 5;
	result = (t_float_v2){0, 0};
	iteration = 0;
	while (iteration < 256)
	{
		middle = 2 * result.x * result.y;
		result.x = (result.x * result.x) - (result.y * result.y) + position.x;
		result.y = middle + position.y;
		if (result.x > 3.0 || result.x < -3.0
			|| result.y > 3.0 || result.y < -3.0)
			return ((t_float_v4){0, 0, 0, 0});
		iteration++;
	}
	return ((t_float_v4){0, 0, 1, 0.5});
}

t_float_v4	noise_rgb(
	const t_rt_obj *object, t_rt_ray ray)
{
	const t_float_v2	texture_position
		= float_v2_bmul(rt_get_texture_position(object, ray.support), 10);
	t_float_v4			color;

	color.x = (float_v2_noise(texture_position, 8593455) + 1) * 0.5;
	color.y = (float_v2_noise(texture_position, 1238129) + 1) * 0.5;
	color.z = (float_v2_noise(texture_position, 71253234) + 1) * 0.5;
	color.w = 0.5;
	return (color);
}

t_float_v4	noise_monochrome(const t_rt_obj *object, t_rt_ray ray)
{
	const t_float_v2	texture_position
		= rt_get_texture_position(object, ray.support);
	const float			brightness
		= (float_v2_noise(texture_position, 574854334) + 1) * 0.5;

	return ((t_float_v4){
		brightness,
		brightness,
		brightness,
		0
	});
}
