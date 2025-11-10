/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   float_v2_noise.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 14:20:20 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/08 13:12:40 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdint.h>
#include <math.h>
#include "float_v2.h"
#include "uint32_v2.h"

static t_float_v2	skew(t_float_v2 position, float skew_factor)
{
	skew_factor *= position.x + position.y;
	return (float_v2_badd(position, skew_factor));
}

static float	get_contribution(t_float_v2 position, t_float_v2 gradient)
{
	float	contribution;

	contribution = 0.5 - position.x * position.x - position.y * position.y;
	if (contribution < 0)
		return (0);
	contribution *= contribution;
	return (contribution * contribution * float_v2_scalar(position, gradient));
}

t_float_v2	float_v2_hash(t_float_v2 position, uint32_t seed)
{
	t_uint32_v2	values;
	uint32_t	intermediary;

	values.x = (uint32_t)position.x;
	values.y = (uint32_t)position.y;
	values.x ^= values.x << 12;
	values.y ^= values.y << 12;
	values.x *= 625365343;
	values.y *= 987924347;
	intermediary = (values.x + values.y) ^ seed;
	intermediary ^= intermediary << 12;
	values.x = intermediary * 1234723823;
	values.y = intermediary * 897592349;
	return ((t_float_v2){((float)values.x / 2147483648.0) - 1,
		((float)values.y / 2147483648.0) - 1});
}

float	float_v2_noise(t_float_v2 position, uint32_t seed)
{
	t_float_v2	skewed;
	t_float_v2	relative;
	t_float_v2	positions[3];
	t_float_v2	gradients[3];
	float		noise;

	position = (t_float_v2){position.x + 0.9 * position.y,
		position.y - 0.9 * position.x};
	skewed = skew(position, 0.366025403784);
	positions[0] = (t_float_v2){floor(skewed.x), floor(skewed.y)};
	relative = float_v2_sub(skewed, positions[0]);
	positions[1] = float_v2_badd(positions[0], 1);
	positions[2] = float_v2_add(positions[0], (t_float_v2){
			(float)(relative.x > relative.y),
			(float)(relative.x <= relative.y)});
	gradients[0] = float_v2_hash(positions[0], seed);
	gradients[1] = float_v2_hash(positions[1], seed);
	gradients[2] = float_v2_hash(positions[2], seed);
	positions[0] = float_v2_sub(position, skew(positions[0], -0.211324865405));
	positions[1] = float_v2_sub(position, skew(positions[1], -0.211324865405));
	positions[2] = float_v2_sub(position, skew(positions[2], -0.211324865405));
	noise = 75 * (get_contribution(positions[0], gradients[0])
			+ get_contribution(positions[1], gradients[1])
			+ get_contribution(positions[2], gradients[2]));
	return (noise);
}
