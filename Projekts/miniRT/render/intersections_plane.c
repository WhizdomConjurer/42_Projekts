/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersections_plane.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 13:05:49 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/08 11:25:25 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "objects.h"
#include <math.h>

float	rt_intersect_plane(t_rt_plane *plane, t_rt_ray ray)
{
	t_float_v2	values;

	values.x = float_v3_scalar(plane -> matrix.z, ray.support);
	values.y = float_v3_scalar(plane -> matrix.z, ray.direction);
	return ((plane -> d - values.x) / values.y);
}

float	rt_intersect_circle(t_rt_circle *circle, t_rt_ray ray)
{
	const float	magnitude = rt_intersect_plane(&circle -> plane, ray);

	if (magnitude < RT_EPSILON)
		return (-1);
	rt_expand_ray(&ray, magnitude);
	ray.support = float_v3_sub(ray.support, circle -> plane.position);
	if (float_v3_scalar(ray.support, ray.support) < circle -> radius_squared)
		return (magnitude);
	else
		return (-1);
}

float	rt_intersect_polygon(t_rt_polygon *polygon, t_rt_ray ray)
{
	t_float_v3	axis;
	float		inv_det;
	t_float_v2	texture_position;

	axis = float_v3_cross(ray.direction, polygon -> tension_a);
	inv_det = 1 / float_v3_scalar(polygon -> tension_b, axis);
	ray.support = float_v3_sub(ray.support, polygon -> plane.position);
	texture_position.x = inv_det * float_v3_scalar(ray.support, axis);
	if (texture_position.x < 0 || texture_position.x > 1)
		return (-1);
	axis = float_v3_cross(ray.support, polygon -> tension_b);
	texture_position.y = inv_det * float_v3_scalar(ray.direction, axis);
	if (texture_position.y < 0
		|| (!polygon -> is_parallelogram
			&& texture_position.x + texture_position.y > 1)
		|| (polygon -> is_parallelogram
			&& texture_position.y > 1))
		return (-1);
	return (inv_det * float_v3_scalar(polygon -> tension_a, axis));
}
