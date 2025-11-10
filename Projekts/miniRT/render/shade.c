/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shade.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 21:54:34 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/04 17:43:33 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft_extend/libft.h"
#include "../common.h"
#include "debug_modifier.h"
#include <math.h>

static t_float_v2	get_swizzled_relative(t_float_v3 direction, float largest)
{
	t_float_v2	relative;

	if (largest == direction.x)
		relative = (t_float_v2)
		{direction.z * (1 - 2 * (direction.x > 0)), direction.y};
	else if (largest == direction.y)
		relative = (t_float_v2)
		{direction.x * (1 - 2 * (direction.y < 0)), -direction.z};
	else
		relative = (t_float_v2)
		{direction.x * (1 - 2 * (direction.z < 0)), direction.y};
	relative = float_v2_bmul(relative, 0.5 / fabsf(largest));
	relative = float_v2_badd(relative, 0.5);
	return (relative);
}

static size_t	get_group_index(t_float_v3 direction)
{
	t_float_v2	relative;
	size_t		group_index;
	float		largest;

	if (fabsf(direction.x) > fabsf(direction.y))
		largest = direction.x;
	else
		largest = direction.y;
	if (fabsf(direction.z) > fabsf(largest))
		largest = direction.z;
	if (largest == direction.x)
		group_index = RT_LIGHT_GROUP_GRID_SIZE * (direction.x < 0);
	else if (largest == direction.y)
		group_index = RT_LIGHT_GROUP_GRID_SIZE * (2 + (direction.y < 0));
	else
		group_index = RT_LIGHT_GROUP_GRID_SIZE * (4 + (direction.z < 0));
	relative = get_swizzled_relative(direction, largest);
	relative.x = clamp(0, relative.x, 1 - RT_EPSILON);
	relative.y = clamp(0, relative.y, 1 - RT_EPSILON);
	group_index += (uint32_t)(relative.x * (float)RT_LIGHT_GROUP_GRID_LENGTH)
		+ (uint32_t)(relative.y * (float)RT_LIGHT_GROUP_GRID_LENGTH)
		* RT_LIGHT_GROUP_GRID_LENGTH;
	return (group_index);
}

static bool	should_illuminate(t_rt_light *light, t_float_v3 position)
{
	t_rt_ray	ray;
	t_rt_obj	**group;
	float		magnitude;

	if (light -> culled)
		return (false);
	ray.support = position;
	ray.direction = float_v3_sub(light -> position, position);
	group = light -> groups[get_group_index(float_v3_bmul(ray.direction, -1))];
	while (*group != NULL)
	{
		magnitude = rt_intersect(*(group++), ray);
		if (magnitude > RT_EPSILON && magnitude < 1)
			return (false);
	}
	return (true);
}

static void	illuminate(t_rt_minirt *base,
	t_rt_ray ray, t_float_v3 *lighting, t_rt_obj *object)
{
	const t_float_v3	normal = lighting[0];
	size_t				light_index;
	t_rt_light			*light;
	t_float_v3			direction;
	float				diffuse_brightness;

	ft_bzero(lighting, 2 * sizeof(t_float_v3));
	light_index = 0;
	while (light_index < base -> light_count)
	{
		light = base -> lights + light_index++;
		direction = float_v3_normalize(
				float_v3_sub(light -> position, ray.support));
		diffuse_brightness = float_v3_scalar(normal, direction);
		if (diffuse_brightness <= 0 || !should_illuminate(light, ray.support))
			continue ;
		lighting[0] = float_v3_add(lighting[0], float_v3_bmul(light -> color,
					diffuse_brightness));
		lighting[1] = float_v3_add(lighting[1], float_v3_bmul(light -> color,
					object -> specular_factor
					* powf(clamp(0, float_v3_scalar(ray.direction, direction),
							1), object -> specular_exponent)));
	}
}

t_float_v4	rt_shade(t_rt_minirt *base, t_rt_obj *object, t_rt_ray *ray)
{
	t_float_m3	matrix;
	t_float_v4	color;
	t_float_v3	reduced_color;
	t_float_v3	lighting[2];

	matrix = rt_get_normal_matrix(object, *ray);
	lighting[0] = float_v3_normalize(float_m3_transform(matrix,
				object -> get_normal_offset(object, ray -> support)));
	if (base->dynamic_state.debug_modifier == RT_DEBUG_MODIFIER_RENDER_NORMALS)
		return ((t_float_v4){lighting[0].x, lighting[0].y, lighting[0].z, 0});
	ray -> direction = float_v3_normalize(ray -> direction);
	ray -> direction = float_v3_add(ray->direction, float_v3_bmul(lighting[0],
				-2 * float_v3_scalar(ray -> direction, lighting[0])));
	color = object -> get_color(object, *ray);
	color.w *= (float_v3_scalar(ray -> direction, matrix.z) > 0);
	illuminate(base, *ray, lighting, object);
	reduced_color = (t_float_v3){color.x, color.y, color.z};
	reduced_color = float_v3_add(lighting[1], float_v3_mul(reduced_color,
				float_v3_add(lighting[0], float_v3_bmul(base -> ambient.color,
						base -> ambient.ratio))));
	return ((t_float_v4)
		{reduced_color.x, reduced_color.y, reduced_color.z, color.w});
}
