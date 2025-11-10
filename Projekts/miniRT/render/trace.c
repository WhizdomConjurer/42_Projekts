/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   trace.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 16:45:57 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/02 18:30:38 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../common.h"
#include <math.h>
#include <float.h>
#include<stdio.h>

static t_rt_obj	**prepare_trace(
	t_rt_minirt *base, t_float_v2 view_position, t_rt_ray *ray)
{
	uint32_t	index;

	ray -> support = base -> viewport.position;
	ray -> direction = float_m3_transform(base -> viewport.matrix, (t_float_v3)
		{view_position.x, view_position.y, 1});
	view_position = float_v2_add(base -> view_bound, view_position);
	view_position.x /= base -> view_bound.x * 2;
	view_position.y /= base -> view_bound.y * 2;
	view_position.x = clamp(0, view_position.x, 1 - RT_EPSILON);
	view_position.y = clamp(0, view_position.y, 1 - RT_EPSILON);
	view_position = float_v2_bmul(view_position, base -> group_grid_length);
	index = (uint32_t)view_position.x + (uint32_t)view_position.y
		* base -> group_grid_length;
	return (base -> view_groups + (base -> obj_count + 1) * index);
}

static t_rt_obj	*get_closest_intersection_in_group(
	t_rt_obj **group, t_rt_ray *ray_pt)
{
	const t_rt_ray	ray = *ray_pt;
	float			magnitude;
	float			minimum_magnitude;
	t_rt_obj		*object;

	minimum_magnitude = FLT_MAX;
	object = NULL;
	while (*group != NULL)
	{
		magnitude = rt_intersect(*group, ray);
		if (magnitude > RT_EPSILON && magnitude < minimum_magnitude)
		{
			object = *group;
			minimum_magnitude = magnitude;
		}
		group++;
	}
	if (minimum_magnitude == FLT_MAX)
		return (NULL);
	return (rt_expand_ray(ray_pt, minimum_magnitude), object);
}

t_rt_obj	*rt_get_closest_intersection(
	t_rt_obj *objects, size_t object_count, t_rt_ray *ray_pt)
{
	const t_rt_ray	ray = *ray_pt;
	float			magnitude;
	float			minimum_magnitude;
	t_rt_obj		*object;
	size_t			object_index;

	minimum_magnitude = FLT_MAX;
	object_index = 0;
	object = NULL;
	while (object_index < object_count)
	{
		if (!objects[object_index].culled)
		{
			magnitude = rt_intersect(objects + object_index, ray);
			if (magnitude > RT_EPSILON && magnitude < minimum_magnitude)
			{
				object = objects + object_index;
				minimum_magnitude = magnitude;
			}
		}
		object_index++;
	}
	if (minimum_magnitude == FLT_MAX)
		return (NULL);
	return (rt_expand_ray(ray_pt, minimum_magnitude), object);
}

static t_float_v3	combine_colors(t_float_v4 *colors, int8_t bounce)
{
	t_float_v3	combined_color;
	t_float_v4	*color;

	combined_color = (t_float_v3){0, 0, 0};
	while (bounce-- > 0)
	{
		color = colors + bounce;
		combined_color = float_v3_add(
				float_v3_bmul(combined_color, color -> w),
				float_v3_bmul((t_float_v3){color -> x, color -> y, color -> z},
					1 - color -> w));
	}
	combined_color.x = clamp(0, combined_color.x, 1);
	combined_color.y = clamp(0, combined_color.y, 1);
	combined_color.z = clamp(0, combined_color.z, 1);
	return (combined_color);
}

#define RT_BOUNCE_MAX 5

t_float_v4	rt_shade(t_rt_minirt *base, t_rt_obj *object, t_rt_ray *ray);

t_float_v3	rt_trace(t_rt_minirt *base, t_float_v2 view_position)
{
	t_rt_ray			ray;
	t_float_v4			colors[RT_BOUNCE_MAX];
	int8_t				bounce;
	t_rt_obj			*object;
	t_rt_obj **const	group = prepare_trace(base, view_position, &ray);

	bounce = 0;
	while (bounce < RT_BOUNCE_MAX && (bounce == 0 || colors[bounce - 1].w > 0))
	{
		if (bounce == 0)
			object = get_closest_intersection_in_group(group, &ray);
		else
			object = rt_get_closest_intersection(
					base -> objects, base -> obj_count, &ray);
		if (object == NULL)
		{
			ray.support = base -> get_sky_color(ray.direction);
			colors[bounce++] = (t_float_v4)
			{ray.support.x, ray.support.y, ray.support.z, 0};
			break ;
		}
		colors[bounce++] = rt_shade(base, object, &ray);
	}
	return (combine_colors(colors, bounce));
}
