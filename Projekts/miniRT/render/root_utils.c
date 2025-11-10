/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   root_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 18:07:42 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/30 18:12:55 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "objects.h"
#include <math.h>

float	rt_min_step(const t_rt_torus *to)
{
	float	rrr;
	float	r;
	float	sb;

	rrr = sqrtf(to->major_radius_squared);
	r = sqrtf(to->tube_radius_squared);
	sb = (rrr + r) / 12.0f;
	if (sb > 0.02f)
		return (sb);
	else
		return (0.02f);
}

float	rt_eval_f(const t_rt_torus *to, t_rt_tori tori, float t)
{
	t_float_v3	p;

	p = v3_add_scaled(tori.ray.support, tori.ray.direction, t);
	return (torus_f_local(to, p));
}

int	rt_crossed(float f_prev, float f_cur)
{
	return ((f_prev <= 0.0f && f_cur >= 0.0f)
		|| (f_prev >= 0.0f && f_cur <= 0.0f));
}

float	rt_next_t(float t, float step, float tmax)
{
	float	n;

	n = t + step;
	if (n < tmax)
		return (n);
	else
		return (tmax);
}

int	rt_sign_change(float a, float b)
{
	return ((a <= 0.0f && b >= 0.0f) || (a >= 0.0f && b <= 0.0f));
}
