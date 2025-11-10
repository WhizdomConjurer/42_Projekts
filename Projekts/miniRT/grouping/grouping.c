/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   grouping.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 11:10:46 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/04 12:22:35 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "grouping.h"
#include <math.h>

// This check works by pointing the plane normals inwards, performing a
// plane intersection from the center of the sphere along the plane normal
// then checking if the magnitude exceeds the sphere's radius.

bool	rt_is_sphere_in_group(t_rt_sphere sphere, t_rt_plane *planes)
{
	const float	radius = sqrt(sphere.radius_squared);
	size_t		plane_index;
	t_rt_plane	*plane;

	plane_index = 0;
	while (plane_index < 4)
	{
		plane = planes + plane_index;
		if (rt_intersect_plane(plane, (t_rt_ray)
				{sphere.position, plane -> matrix.z}) > radius)
			return (false);
		plane_index++;
	}
	return (true);
}

// Here we first check if any of the four corners intersect with the poly,
// if that check fails, we check if any of the 3 or 4 vertices of the poly are
// within the group as though they were spheres with a radius of 0.

bool	rt_is_polygon_in_group(t_rt_polygon *polygon, t_rt_plane *planes)
{
	const int	vertex_count = 3 + polygon -> is_parallelogram;
	int			vertex_index;
	t_float_v3	vertices[4];
	size_t		plane_index;

	vertices[0] = polygon -> plane.position;
	vertices[1] = float_v3_add(vertices[0], polygon -> tension_a);
	vertices[2] = float_v3_add(vertices[0], polygon -> tension_b);
	vertices[3] = float_v3_add(vertices[1], polygon -> tension_b);
	plane_index = 0;
	while (plane_index < 4)
	{
		vertex_index = -1;
		while (++vertex_index < vertex_count)
			if (rt_intersect_plane(planes, (t_rt_ray)
					{vertices[vertex_index], planes -> matrix.z}) <= 0)
				break ;
		if (vertex_index == vertex_count)
			return (false);
		planes++;
		plane_index++;
	}
	return (true);
}

// It is sufficient to test for plane intersections at the corners of the group

bool	rt_is_plane_in_view_group(
	t_rt_plane *plane, t_rt_viewport *viewport, t_float_v3 *directions)
{
	t_rt_ray	ray;
	int			direction_index;

	ray.support = viewport -> position;
	direction_index = 0;
	while (direction_index < 4)
	{
		ray.direction = directions[direction_index];
		if (rt_intersect_plane(plane, ray) > 0)
			return (true);
		direction_index++;
	}
	return (false);
}

t_rt_plane	rt_generate_sparse_plane(
	t_float_v3 position, t_float_v3 left, t_float_v3 right)
{
	t_rt_plane	plane;

	plane.position = position;
	plane.matrix.x = float_v3_normalize(left);
	plane.matrix.y = float_v3_normalize(right);
	plane.matrix.z = float_v3_normalize(float_v3_cross(left, right));
	plane.d = float_v3_scalar(position, plane.matrix.z);
	return (plane);
}
