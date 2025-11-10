/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   occlusion_culling.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 11:17:28 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/07 17:09:05 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "occlusion_culling.h"
#include <math.h>

static void	cull_light(
	t_float_v3 position, t_rt_obj *object, t_rt_light *light)
{
	t_rt_ray	ray;
	float		magnitude;
	t_rt_sphere	*sphere;
	t_float_v3	difference_a;
	t_float_v3	difference_b;

	if (light -> culled)
		return ;
	if (object -> type == RT_OBJECT_PLANE)
	{
		ray.support = position;
		ray.direction = float_v3_sub(light -> position, position);
		magnitude = rt_intersect_plane(object -> equation, ray);
		light -> culled = (magnitude > 0 && magnitude < 1);
	}
	else if (object -> type == RT_OBJECT_SPHERE)
	{
		sphere = object -> equation;
		difference_a = float_v3_sub(position, sphere -> position);
		difference_b = float_v3_sub(light -> position, sphere -> position);
		light -> culled = ((float_v3_scalar(difference_a, difference_a)
					< sphere -> radius_squared)
				!= (float_v3_scalar(difference_b, difference_b)
					< sphere -> radius_squared));
	}
}

bool	rt_cull_polygon_by_plane(
				t_float_v3 position, t_rt_plane *plane, t_rt_polygon *polygon);
bool	rt_cull_sphere_by_plane(
				t_float_v3 position, t_rt_plane *plane, t_rt_sphere sphere);

static void	cull_object_by_plane(
	t_float_v3 position, t_rt_plane *plane, t_rt_obj *object)
{
	if (object -> culled)
		return ;
	if (object -> type == RT_OBJECT_PLANE)
		return ;
	if (object -> type == RT_OBJECT_POLYGON)
		object -> culled = rt_cull_polygon_by_plane(position, plane,
				object -> equation);
	else
		object -> culled = rt_cull_sphere_by_plane(position, plane,
				rt_create_bounding_sphere(object));
}

bool	rt_cull_plane_by_sphere(t_rt_sphere *sphere, t_rt_plane *plane);
bool	rt_cull_sphere_by_sphere(
				t_rt_sphere *sphere, t_rt_sphere bounding_sphere);

static void	cull_object_by_sphere(t_rt_sphere *sphere, t_rt_obj *object)
{
	if (object -> culled)
		return ;
	if (object -> type == RT_OBJECT_PLANE)
		object -> culled = rt_cull_plane_by_sphere(sphere,
				object -> equation);
	else
		object -> culled = rt_cull_sphere_by_sphere(sphere,
				rt_create_bounding_sphere(object));
}

void	rt_cull(t_rt_minirt *base, t_float_v3 position)
{
	size_t		index;
	size_t		object_index;
	t_rt_obj	*object;
	t_rt_sphere	*sphere;

	if (!base -> dynamic_state.enable_culling)
		return ;
	object_index = 0;
	while (object_index < base -> obj_count)
	{
		object = base -> objects + object_index++;
		index = 0;
		while (index < base -> light_count)
			cull_light(position, object, base -> lights + index++);
		index = 0;
		while (object -> type == RT_OBJECT_PLANE && index < base -> obj_count)
			cull_object_by_plane(
				position, object -> equation, base -> objects + index++);
		sphere = object -> equation;
		if (object -> type == RT_OBJECT_SPHERE && float_v3_length(
				float_v3_sub(position, sphere -> position))
			< sqrt(sphere -> radius_squared))
			while (index < base -> obj_count)
				cull_object_by_sphere(sphere, base -> objects + index++);
	}
}

void	rt_decull(t_rt_minirt *base)
{
	size_t	index;

	index = 0;
	while (index < base -> obj_count)
		base -> objects[index++].culled = false;
	index = 0;
	while (index < base -> light_count)
		base -> lights[index++].culled = false;
}
