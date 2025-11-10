/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   root.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 16:06:42 by reriebsc          #+#    #+#             */
/*   Updated: 2025/10/03 09:22:26 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "objects.h"
#include <math.h>

int	bracket_root(const t_rt_torus *to, t_rt_tori tori, float *a, float *b)
{
	float	step;
	float	t;
	float	f_prev;
	int		guard;

	step = rt_min_step(to);
	if (tori.tmin < RT_EPSILON)
		t = RT_EPSILON;
	else
		t = tori.tmin;
	f_prev = rt_eval_f(to, tori, t);
	guard = 0;
	while (t < tori.tmax && guard++ < 256)
	{
		if (rt_crossed(f_prev, rt_eval_f(to, tori,
					rt_next_t(t, step, tori.tmax))))
		{
			*a = t;
			*b = rt_next_t(t, step, tori.tmax);
			return (1);
		}
		t = rt_next_t(t, step, tori.tmax);
		f_prev = rt_eval_f(to, tori, t);
	}
	return (0);
}

static inline float	rt_dir_deriv(const t_rt_torus *to, t_rt_tori tori, float t)
{
	t_float_v3	p;
	t_float_v3	g;

	p = v3_add_scaled(tori.ray.support, tori.ray.direction, t);
	g = torus_grad_local(to, p);
	return (float_v3_scalar(g, tori.ray.direction));
}

static float	rt_bisect_root(const t_rt_torus *to,
		t_rt_tori tori, float a, float b)
{
	int		i;
	float	m;
	float	fm;
	float	fa;

	i = 0;
	while (i < 28)
	{
		m = 0.5f * (a + b);
		fm = rt_eval_f(to, tori, m);
		if (fabsf(fm) < RT_EPSILON)
		{
			a = m;
			b = m;
			break ;
		}
		fa = rt_eval_f(to, tori, a);
		if (rt_sign_change(fa, fm))
			b = m;
		else
			a = m;
		++i;
	}
	return (0.5f * (a + b));
}

static float	rt_newton_polish(const t_rt_torus *to, t_rt_tori tori, float t)
{
	int			k;
	float		f;
	float		df;
	t_float_v3	p;

	k = 0;
	while (k < 5)
	{
		p = v3_add_scaled(tori.ray.support, tori.ray.direction, t);
		f = torus_f_local(to, p);
		df = rt_dir_deriv(to, tori, t);
		if (fabsf(df) < RT_EPSILON)
			break ;
		t -= f / df;
		++k;
	}
	return (t);
}

float	refine_root(const t_rt_torus *to, t_rt_tori tori, float a, float b)
{
	float	t0;

	t0 = rt_bisect_root(to, tori, a, b);
	return (rt_newton_polish(to, tori, t0));
}
