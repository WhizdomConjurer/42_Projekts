/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersect_torus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 16:35:32 by reriebsc          #+#    #+#             */
/*   Updated: 2025/10/04 18:05:14 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "objects.h"
#include <math.h>

t_float_v3	v3_add_scaled(t_float_v3 a, t_float_v3 b, float t)
{
	return ((t_float_v3){a.x + b.x * t, a.y + b.y * t, a.z + b.z * t});
}

float	torus_f_local(const t_rt_torus *to, t_float_v3 p)
{
	const float	x2 = p.x * p.x;
	const float	y2 = p.y * p.y;
	const float	z2 = p.z * p.z;
	const float	s = (x2 + y2 + z2) + (to->major_radius_squared
			- to->tube_radius_squared);

	return (s * s - 4.0f * to->major_radius_squared * (x2 + y2));
}

t_float_v3	torus_grad_local(const t_rt_torus *to, t_float_v3 p)
{
	const float	r2 = to->major_radius_squared;
	const float	x = p.x, y = p.y, z = p.z;
	const float	s = (x * x + y * y + z * z) + (r2 - to->tube_radius_squared);

	return ((t_float_v3){
		4.0f * x * s - 8.0f * r2 * x,
		4.0f * y * s - 8.0f * r2 * y,
		4.0f * z * s
	});
}

float	rt_intersect_torus(t_rt_torus *to, t_rt_ray ray)
{
	t_rt_tori	tori;
	const float	tmax = 1000000.0f;
	float		a;
	float		b;
	float		t;

	tori.tmin = RT_EPSILON;
	tori.tmax = 1000000.0f;
	ray.support = float_v3_sub(ray.support, to->position);
	ray.support = float_m3_transform(to->matrix, ray.support);
	ray.direction = float_m3_transform(to->matrix, ray.direction);
	tori.ray = ray;
	if (!bracket_root(to, tori, &a, &b))
		return (-1.0f);
	t = refine_root(to, tori, a, b);
	if (t > RT_EPSILON && t < tmax)
		return (t);
	return (-1.0f);
}
