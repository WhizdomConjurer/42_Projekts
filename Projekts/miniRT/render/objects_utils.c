/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   objects_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 19:17:26 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/06 20:39:42 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "objects.h"
#include <math.h>

t_float_v3	rt_get_torus_normal(t_rt_torus *torus, t_float_v3 position)
{
	const t_float_v3	axis = float_v3_normalize(torus -> orientation);
	const t_float_v3	relative = float_v3_sub(position, torus -> position);
	const t_float_v3	parallel = float_v3_bmul(
			axis, float_v3_scalar(relative, axis));
	const t_float_v3	perpendicular = float_v3_sub(relative, parallel);
	const float			rho_squared
		= float_v3_scalar(perpendicular, perpendicular);

	if (rho_squared > RT_EPSILON)
		return (float_v3_bmul(perpendicular,
				sqrt(rho_squared) - sqrt(torus -> major_radius_squared)));
	else
		return (axis);
}

t_float_v3	rt_get_paraboloid_normal(
	t_rt_paraboloid *paraboloid, t_float_v3 position)
{
	t_float_v3	relative;
	float		factor;

	relative = float_m3_transform(paraboloid -> matrix, float_v3_sub(position,
				paraboloid -> position));
	factor = 2 * paraboloid -> open_factor;
	relative.x *= factor;
	relative.y *= factor;
	relative.z = -1;
	return (float_m3_transform(
			float_m3_transpose(paraboloid -> matrix), relative));
}

t_rt_sphere	rt_create_bounding_sphere_paraboloid(t_rt_paraboloid *paraboloid)
{
	t_rt_sphere	sphere;
	const float	half_height = paraboloid -> height * 0.5;

	sphere.position = float_v3_add(paraboloid -> position, float_v3_bmul(
				paraboloid -> orientation, paraboloid -> height * 0.5));
	sphere.radius_squared = half_height * half_height;
	return (sphere);
}

t_rt_sphere	rt_create_bounding_sphere_polygon(t_rt_polygon *polygon)
{
	t_rt_sphere			sphere;
	t_float_v3			diagonal;

	if (polygon -> is_parallelogram)
	{
		diagonal = float_v3_add(polygon -> tension_a, polygon -> tension_b);
		sphere.position = float_v3_add(polygon -> plane.position,
				float_v3_bmul(diagonal, 0.5));
		sphere.radius_squared = float_v3_scalar(diagonal, diagonal);
		diagonal = float_v3_sub(
				float_v3_add(polygon -> plane.position, polygon -> tension_a),
				float_v3_add(polygon -> plane.position, polygon -> tension_b));
		sphere.radius_squared
			= fmax(sphere.radius_squared, float_v3_scalar(diagonal, diagonal));
		return (sphere);
	}
	sphere.position = polygon -> plane.position;
	sphere.radius_squared = fmax(
			float_v3_scalar(polygon -> tension_a, polygon -> tension_a),
			float_v3_scalar(polygon -> tension_b, polygon -> tension_b));
	return (sphere);
}
