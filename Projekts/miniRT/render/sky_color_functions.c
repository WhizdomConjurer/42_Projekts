/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sky_color_functions.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 11:06:22 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/02 19:55:44 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "sky_color_functions.h"
#include "../MLX42/include/MLX42/MLX42.h"
#include "../math/float_v2.h"
#include "../math/float_m3.h"
#include "../math/uint32_v3.h"
#include "utils.h"
#include <math.h>

t_float_v3	standard_sky_color(t_float_v3 direction)
{
	return ((t_float_v3){0, 0, 0});
	(void)direction;
}

t_float_v3	direction_as_color(t_float_v3 direction)
{
	return (float_v3_bmul(float_v3_badd(direction, 1), 0.5));
}

t_float_v3	earth_day(t_float_v3 direction)
{
	t_float_v3	position;
	float		clouds;
	float		factor;
	uint32_t	seed;

	if (direction.y <= 0)
		return ((t_float_v3){0, 0, 0});
	position.x = 421 + (direction.x / direction.y) * 0.1;
	position.y = 543 + (direction.z / direction.y) * 0.1;
	position.z = -67 + mlx_get_time() * 0.001;
	clouds = 0;
	factor = 0.5;
	seed = 1283847349;
	while (factor > 0.001 && clouds > -0.25)
	{
		clouds += float_v3_noise(position, seed) * factor;
		position = float_v3_bmul(position, 2);
		seed = (seed << 1) ^ (seed >> 1);
		factor *= 0.5;
	}
	if (clouds < 0.25)
		return ((t_float_v3){0, 0.6 - 0.4 * direction.y, 1.0});
	clouds = 1 - (clouds - 0.25) * 2;
	return ((t_float_v3){clouds, clouds, clouds});
}

t_float_v3	earth_night(t_float_v3 direction)
{
	t_float_v2	angles;
	uint32_t	hash;

	angles.x = atan2(direction.x, direction.z);
	angles.y = atan2(direction.y, sqrt(direction.x
				* direction.x + direction.z * direction.z));
	hash = (uint32_t)floor(angles.x * 500) * 73856093
		^ (uint32_t)floor(angles.y * 500) * 83492791;
	if (hash % 10000 > 9900)
		return ((t_float_v3){1, 1, 1});
	return ((t_float_v3){0, 0, 0});
}
