/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_position.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 15:43:45 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/04 18:25:02 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <math.h>
#include "objects.h"

t_float_v2	rt_plane_texture_position(
	t_rt_plane *plane, t_float_v3 world_position)
{
	return ((t_float_v2){float_v3_scalar(plane -> matrix.x, world_position),
		float_v3_scalar(plane -> matrix.y, world_position)});
}

t_float_v2	rt_sphere_texture_position(
	t_rt_sphere *sphere, t_float_v3 world_position)
{
	t_float_v2	texture_position;
	t_float_v3	normal;

	normal = float_v3_sub(world_position, sphere -> position);
	texture_position.x = atan2(normal.x, normal.z);
	texture_position.y = atan2(sqrt(normal.x * normal.x
				+ normal.z * normal.z), normal.y);
	texture_position.x /= M_PI;
	texture_position.y /= M_PI;
	return (texture_position);
}

t_float_v2	rt_tube_texture_position(
	t_rt_tube *tube, t_float_v3 world_position)
{
	t_float_v2	texture_position;

	world_position = float_m3_transform(tube -> matrix,
			float_v3_sub(world_position, tube -> position));
	texture_position.x = atan2(world_position.x, world_position.y);
	texture_position.y = world_position.z;
	return (texture_position);
}

t_float_v2	rt_torus_texture_position(
	t_rt_torus *torus, t_float_v3 world_position)
{
	float		major_radius;
	t_float_v3	relative;
	float		rho;

	major_radius = sqrt(torus -> major_radius_squared);
	relative = float_m3_transform(torus -> matrix,
			float_v3_sub(world_position, torus -> position));
	rho = sqrt(relative.x * relative.x + relative.y + relative.y);
	return ((t_float_v2){atan2(relative.y, relative.x) / M_PI,
		atan2(relative.z, rho - major_radius)});
}
