/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersections.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 12:46:43 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/08 11:25:21 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <math.h>
#include "objects.h"

t_float_v2	quadratic_formula(float a, float b, float c)
{
	float	nominator;

	nominator = b * b - 4 * a * c;
	if (nominator <= 0)
		return ((t_float_v2){-1, -1});
	a *= 2;
	return ((t_float_v2){
		(-b + sqrt(nominator)) / a, (-b - sqrt(nominator)) / a});
}

float	rt_intersect_sphere(t_rt_sphere *sphere, t_rt_ray ray)
{
	t_float_v2	magnitudes;

	ray.support = float_v3_sub(ray.support, sphere -> position);
	magnitudes = quadratic_formula(
			float_v3_scalar(ray.direction, ray.direction),
			2 * float_v3_scalar(ray.support, ray.direction),
			float_v3_scalar(ray.support, ray.support)
			- sphere -> radius_squared);
	if (magnitudes.x <= magnitudes.y || magnitudes.y < RT_EPSILON)
		return (magnitudes.x);
	else
		return (magnitudes.y);
}

float	rt_intersect_tube(t_rt_tube *tube, t_rt_ray ray)
{
	t_float_v2	flat_ray[2];
	t_float_v2	magnitudes;
	t_rt_ray	ray_copy;
	bool		is_minus_in_range;

	ray.support = float_m3_transform(tube -> matrix,
			float_v3_sub(ray.support, tube -> position));
	ray.direction = float_m3_transform(tube -> matrix, ray.direction);
	flat_ray[0] = (t_float_v2){ray.support.x, ray.support.y};
	flat_ray[1] = (t_float_v2){ray.direction.x, ray.direction.y};
	magnitudes = quadratic_formula(float_v2_scalar(flat_ray[1], flat_ray[1]),
			2 * float_v2_scalar(flat_ray[0], flat_ray[1]),
			float_v2_scalar(flat_ray[0], flat_ray[0]) - tube->radius_squared);
	if (magnitudes.x == -1 && magnitudes.y == -1)
		return (-1);
	ray_copy = ray;
	rt_expand_ray(&ray, magnitudes.x);
	rt_expand_ray(&ray_copy, magnitudes.y);
	is_minus_in_range = (ray_copy.support.z >= 0
			&& ray_copy.support.z < tube -> height);
	if (ray.support.z >= 0 && ray.support.z < tube -> height
		&& (magnitudes.x <= magnitudes.y || magnitudes.y < RT_EPSILON
			|| !is_minus_in_range))
		return (magnitudes.x);
	return ((magnitudes.y * is_minus_in_range) - !is_minus_in_range);
}
