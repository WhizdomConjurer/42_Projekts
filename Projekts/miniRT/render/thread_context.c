/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_context.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 18:03:28 by ghodges           #+#    #+#             */
/*   Updated: 2025/09/28 14:59:34 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipeline.h"

void	rt_remove_thread_context(t_rt_minirt *base)
{
	(void)base;
}

bool	rt_create_thread_context(t_rt_minirt *base, size_t thread_count)
{
	base -> thread_count = 0;
	return (true);
	(void)thread_count;
}

uint32_t	rt_next_scanline(void *context_vd, uint32_t previous)
{
	return (previous + 1);
	(void)context_vd;
}

void	rt_dispatch_render(t_rt_minirt *base)
{
	t_float_v2	view_increment;

	view_increment.x = base -> view_bound.x
		/ (float)base -> framebuffer -> width;
	view_increment.y = base -> view_bound.y
		/ (float)base -> framebuffer -> height;
	view_increment = float_v2_bmul(view_increment, 2);
	rt_execute_pipeline_stage(base, view_increment,
		RT_PIPELINE_STAGE_RENDER);
	rt_execute_pipeline_stage(base, view_increment,
		RT_PIPELINE_STAGE_RESAMPLE);
}
