/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   normal_offset_functions.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 11:47:46 by ghodges           #+#    #+#             */
/*   Updated: 2025/09/30 15:44:17 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "normal_offset_functions.h"
#include "objects.h"
#include "sample.h"

t_float_v3	standard_normal(const t_rt_obj *object, t_float_v3 world_position)
{
	if (object -> bump_texture != NULL)
		return (rt_sample_normal(object -> bump_texture,
				rt_get_texture_position(object, world_position)));
	return ((t_float_v3){0, 0, 1});
	(void)object;
	(void)world_position;
}

t_float_v3	water_normal(const t_rt_obj *object, t_float_v3 world_position)
{
	float	values[3];

	world_position.x = world_position.x / 2;
	world_position.y = world_position.z / 2;
	if (object -> miscellaneous_count == 0)
		world_position.z = 0;
	else
		world_position.z = mlx_get_time() * 0.8;
	values[0] = float_v3_noise((t_float_v3){world_position.x,
			world_position.y, world_position.z}, 574783431);
	values[1] = float_v3_noise((t_float_v3){world_position.x + RT_EPSILON,
			world_position.y, world_position.z}, 574783431);
	values[2] = float_v3_noise((t_float_v3){world_position.x,
			world_position.y + RT_EPSILON, world_position.z}, 574783431);
	return (float_v3_cross(
			(t_float_v3){RT_EPSILON, 0, (values[1] - values[0]) * 0.02},
		(t_float_v3){0, RT_EPSILON, (values[2] - values[0]) * 0.02}));
	(void)object;
}
