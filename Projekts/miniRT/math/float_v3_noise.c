/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   float_v3_noise.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 17:41:59 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/08 13:03:14 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdint.h>
#include <math.h>
#include "float_v3.h"
#include "uint32_v3.h"

static t_float_v3	skew(t_float_v3 position, float skew_factor)
{
	skew_factor *= position.x + position.y + position.z;
	return (float_v3_badd(position, skew_factor));
}

static float	get_contribution(t_float_v3 position, t_float_v3 gradient)
{
	float	contribution;

	contribution = 0.6
		- position.x * position.x
		- position.y * position.y
		- position.z * position.z;
	if (contribution < 0)
		return (0);
	contribution *= contribution;
	return (contribution * contribution * float_v3_scalar(position, gradient));
}

static void	create_positions(t_float_v3 *positions, t_float_v3 relative)
{
	positions[1] = float_v3_badd(positions[0], 1);
	positions[2] = positions[0];
	positions[2].x += (relative.x > relative.z);
	positions[2].y += (relative.y > relative.x && relative.y > relative.z);
	positions[2].z += (relative.z >= relative.x);
	positions[3] = positions[0];
	positions[3].x += (relative.x >= relative.y);
	positions[3].y += (relative.y > relative.x || relative.y > relative.z);
	positions[3].z += (relative.z >= relative.y);
}

t_float_v3	float_v3_hash(t_float_v3 position, uint32_t seed)
{
	t_uint32_v3	values;
	uint32_t	intermediary;

	values.x = (uint32_t)position.x;
	values.y = (uint32_t)position.y;
	values.z = (uint32_t)position.z;
	values.x ^= values.x << 12;
	values.y ^= values.y << 15;
	values.z ^= values.z << 14;
	intermediary = (values.x + values.y + values.z) ^ seed;
	intermediary ^= intermediary << 13;
	values.x = intermediary * 785349575;
	values.y = intermediary * 129393034;
	values.z = intermediary * 3483234345;
	return ((t_float_v3){((float)values.x / 2147483648.0) - 1,
		((float)values.y / 2147483648.0) - 1,
		((float)values.z / 2147483648.0) - 1});
}

float	float_v3_noise(t_float_v3 position, uint32_t seed)
{
	t_float_v3	skewed;
	t_float_v3	positions[4];
	t_float_v3	gradients[4];

	position = (t_float_v3){position.x - 0.9 * position.z,
		position.y * 1.35, 0.9 * position.x + position.z};
	skewed = skew(position, 1 / 3);
	positions[0] = (t_float_v3){
		floor(skewed.x), floor(skewed.y), floor(skewed.z)};
	create_positions(positions, float_v3_sub(skewed, positions[0]));
	gradients[0] = float_v3_hash(positions[0], seed);
	gradients[1] = float_v3_hash(positions[1], seed);
	gradients[2] = float_v3_hash(positions[2], seed);
	gradients[3] = float_v3_hash(positions[3], seed);
	positions[0] = float_v3_sub(position, skew(positions[0], 1 / 6));
	positions[1] = float_v3_sub(position, skew(positions[1], 1 / 6));
	positions[2] = float_v3_sub(position, skew(positions[2], 1 / 6));
	positions[3] = float_v3_sub(position, skew(positions[3], 1 / 6));
	return (32 * (get_contribution(positions[0], gradients[0])
			+ get_contribution(positions[1], gradients[1])
			+ get_contribution(positions[2], gradients[2])
			+ get_contribution(positions[3], gradients[3])));
}
