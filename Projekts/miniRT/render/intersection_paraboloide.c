/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersection_paraboloide.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 18:27:39 by reriebsc          #+#    #+#             */
/*   Updated: 2025/10/05 13:42:40 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "objects.h"
#include <math.h>

static inline t_rt_ray	ray_to_local(const t_rt_paraboloid *pa, t_rt_ray r)
{
	t_rt_ray	o;

	o.support = float_m3_transform(pa->matrix,
			float_v3_sub(r.support, pa->position));
	o.direction = float_m3_transform(pa->matrix, r.direction);
	return (o);
}

static inline int	solve_quadratic_stable(float a, float b,
		float c, t_float_v2 *out)
{
	float	disc;
	float	root;
	float	q;
	float	r0;
	float	tmp;

	disc = b * b - 4.0f * a * c;
	if (disc < 0.0f)
		return (0);
	root = sqrtf(disc);
	if (b > 0.0f)
		q = -0.5f * (b + root);
	else
		q = -0.5f * (b - root);
	r0 = q / a;
	out->y = c / q;
	if (r0 > out->y)
	{
		tmp = r0;
		r0 = out->y;
		out->y = tmp;
	}
	out->x = r0;
	return (1);
}

static inline int	root_valid(const t_rt_paraboloid *pa,
		t_rt_ray r_local, float t)
{
	t_rt_ray	tmp;
	float		p;
	float		zmin;
	float		zmax;

	if (t <= RT_EPSILON)
		return (0);
	tmp = r_local;
	rt_expand_ray(&tmp, t);
	p = pa->open_factor;
	if (p >= 0.0f)
	{
		zmin = 0.0f;
		zmax = pa->height;
	}
	else
	{
		zmin = -pa->height;
		zmax = 0.0f;
	}
	if (tmp.support.z < zmin - RT_EPSILON)
		return (0);
	if (tmp.support.z > zmax + RT_EPSILON)
		return (0);
	return (1);
}

static inline t_float_v3	paraboloid_coeffs_vec(const t_rt_paraboloid *pa,
		t_rt_ray r)
{
	t_float_v3	coeff;
	float		p;
	t_float_v3	s;
	t_float_v3	d;

	p = pa->open_factor;
	s = r.support;
	d = r.direction;
	coeff.x = p * (d.x * d.x + d.y * d.y);
	coeff.y = 2.0f * p * (s.x * d.x + s.y * d.y) - d.z;
	coeff.z = p * (s.x * s.x + s.y * s.y) - s.z;
	return (coeff);
}

float	rt_intersect_paraboloid(t_rt_paraboloid *pa, t_rt_ray ray_world)
{
	t_rt_ray	r;
	t_float_v3	coeff;
	t_float_v2	roots;

	r = ray_to_local(pa, ray_world);
	coeff = paraboloid_coeffs_vec(pa, r);
	if (fabsf(coeff.x) < RT_EPSILON)
	{
		if (fabsf(coeff.y) < RT_EPSILON)
			return (-1.0f);
		roots.x = -coeff.z / coeff.y;
		if (root_valid(pa, r, roots.x))
			return (roots.x);
		return (-1.0f);
	}
	if (!solve_quadratic_stable(coeff.x, coeff.y, coeff.z, &roots))
		return (-1.0f);
	if (root_valid(pa, r, roots.x))
		return (roots.x);
	if (root_valid(pa, r, roots.y))
		return (roots.y);
	return (-1.0f);
}
