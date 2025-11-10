/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cull_object_by_object.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 11:44:07 by ghodges           #+#    #+#             */
/*   Updated: 2025/09/29 16:27:45 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../objects.h"
#include <math.h>

bool	rt_cull_polygon_by_plane(
	t_float_v3 position, t_rt_plane *plane, t_rt_polygon *polygon)
{
	float			magnitude;
	t_float_v3		vertices[4];
	size_t			vertex_index;
	const size_t	vertex_count = 3 + polygon -> is_parallelogram;

	vertices[0] = polygon -> plane.position;
	vertices[1] = float_v3_add(vertices[0], polygon -> tension_a);
	vertices[2] = float_v3_add(vertices[0], polygon -> tension_b);
	vertices[3] = float_v3_add(vertices[1], polygon -> tension_b);
	vertex_index = 0;
	while (vertex_index < vertex_count)
	{
		magnitude = rt_intersect_plane(plane, (t_rt_ray){position,
				float_v3_sub(vertices[vertex_index++], position)});
		if (magnitude > 1 || magnitude <= RT_EPSILON)
			return (false);
	}
	return (true);
}

bool	rt_cull_sphere_by_plane(
	t_float_v3 position, t_rt_plane *plane, t_rt_sphere sphere)
{
	t_float_v3	normal;
	float		magnitude;

	normal = plane -> matrix.z;
	if (float_v3_scalar(normal,
			float_v3_sub(plane -> position, position)) > 0)
		normal = float_v3_bmul(normal, -1);
	magnitude = rt_intersect_plane(plane, (t_rt_ray)
		{sphere.position, normal});
	return (magnitude > sqrt(sphere.radius_squared));
}

bool	rt_cull_plane_by_sphere(t_rt_sphere *sphere, t_rt_plane *plane)
{
	t_float_v3	normal;
	float		magnitude;

	normal = plane -> matrix.z;
	if (rt_intersect_plane(plane, (t_rt_ray)
			{sphere -> position, normal}) < RT_EPSILON)
		normal = float_v3_bmul(normal, -1);
	magnitude = rt_intersect_plane(plane, (t_rt_ray)
		{sphere -> position, normal});
	return (magnitude > sqrt(sphere -> radius_squared));
}

bool	rt_cull_sphere_by_sphere(
	t_rt_sphere *sphere, t_rt_sphere bounding_sphere)
{
	return (float_v3_length(
			float_v3_sub(sphere -> position, bounding_sphere.position))
		> sqrt(sphere -> radius_squared) + sqrt(bounding_sphere.radius_squared)
	);
}
