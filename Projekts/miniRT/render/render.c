/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 16:22:04 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/04 20:18:50 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft_extend/libft.h"
#include "pipeline.h"
#include "occlusion_culling/occlusion_culling.h"
#include "../math/uint32_v2.h"
#include <math.h>
#define RT_MSAA_TOLERANCE 0.05f

static bool	should_multisample(
	t_float_v3 *colors, t_uint32_v2 pixel_pos, uint32_t width)
{
	const t_float_v3	old_color = colors[pixel_pos.x + pixel_pos.y * width];
	t_float_v3			delta;

	delta = float_v3_sub(colors[pixel_pos.x + (pixel_pos.y - 1) * width],
			old_color);
	if (fabs(delta.x) > RT_MSAA_TOLERANCE || fabs(delta.y) > RT_MSAA_TOLERANCE
		|| fabs(delta.y) > RT_MSAA_TOLERANCE)
		return (true);
	delta = float_v3_sub(colors[(pixel_pos.x - 1) + pixel_pos.y * width],
			old_color);
	if (fabs(delta.x) > RT_MSAA_TOLERANCE || fabs(delta.y) > RT_MSAA_TOLERANCE
		|| fabs(delta.y) > RT_MSAA_TOLERANCE)
		return (true);
	delta = float_v3_sub(colors[(pixel_pos.x + 1) + pixel_pos.y * width],
			old_color);
	if (fabs(delta.x) > RT_MSAA_TOLERANCE || fabs(delta.y) > RT_MSAA_TOLERANCE
		|| fabs(delta.y) > RT_MSAA_TOLERANCE)
		return (true);
	delta = float_v3_sub(colors[pixel_pos.x + (pixel_pos.y + 1) * width],
			old_color);
	if (fabs(delta.x) > RT_MSAA_TOLERANCE || fabs(delta.y) > RT_MSAA_TOLERANCE
		|| fabs(delta.y) > RT_MSAA_TOLERANCE)
		return (true);
	return (false);
}

t_float_v3	rt_trace(t_rt_minirt *base, t_float_v2 view_position);

static void	resample(t_rt_minirt *base, t_float_v2 view_increment,
	t_float_v2 view_position, t_uint32_v2 pixel_pos)
{
	t_float_v3	color;
	uint32_t	pixel_index;

	pixel_index = pixel_pos.x + pixel_pos.y * base -> framebuffer -> width;
	color = base -> bare_colors[pixel_index];
	if (base -> dynamic_state.use_msaa && pixel_pos.x > 0 && pixel_pos.y > 0
		&& pixel_pos.x < base -> framebuffer -> width - 1
		&& pixel_pos.y < base -> framebuffer -> height - 1
		&& should_multisample(base -> bare_colors, pixel_pos,
			base -> framebuffer -> width))
	{
		view_increment = float_v2_bmul(view_increment, 0.5);
		view_position.x += view_increment.x;
		color = float_v3_add(color, rt_trace(base, view_position));
		view_position.y += view_increment.y;
		color = float_v3_add(color, rt_trace(base, view_position));
		view_position.x -= view_increment.x;
		color = float_v3_add(color, rt_trace(base, view_position));
		color = float_v3_bmul(color, 0.25);
	}
	pixel_index *= 4;
	base -> framebuffer -> pixels[pixel_index++] = (uint8_t)(color.x * 255);
	base -> framebuffer -> pixels[pixel_index++] = (uint8_t)(color.y * 255);
	base -> framebuffer -> pixels[pixel_index++] = (uint8_t)(color.z * 255);
	base -> framebuffer -> pixels[pixel_index] = 255;
}

uint32_t	rt_next_scanline(void *context_vd, uint32_t previous);

void	rt_execute_pipeline_stage(
	t_rt_minirt *base, t_float_v2 view_increment, int8_t stage)
{
	t_uint32_v2	pixel_pos;
	t_float_v2	view_position;

	pixel_pos.x = 0;
	pixel_pos.y = rt_next_scanline(base -> thread_context, UINT32_MAX);
	while (pixel_pos.y < base -> framebuffer -> height)
	{
		view_position.x
			= -base -> view_bound.x + view_increment.x * pixel_pos.x;
		view_position.y
			= base -> view_bound.y - view_increment.y * pixel_pos.y;
		if (stage == RT_PIPELINE_STAGE_RENDER)
			base -> bare_colors[pixel_pos.x + pixel_pos.y
				* (base -> framebuffer -> width)]
				= rt_trace(base, view_position);
		else
			resample(base, view_increment, view_position, pixel_pos);
		pixel_pos.x++;
		if (pixel_pos.x < base -> framebuffer -> width)
			continue ;
		pixel_pos.x = 0;
		pixel_pos.y = rt_next_scanline(base -> thread_context, pixel_pos.y);
	}
}

void		rt_generate_view_groups(t_rt_minirt *base, t_float_v2 view_bound);
void		rt_dispatch_render(t_rt_minirt *base);
void		rt_render_debug_text(t_rt_minirt *base);

void	rt_render(t_rt_minirt *base)
{
	base -> view_bound.x = tan((base -> viewport.fov / 360) * M_PI);
	base -> view_bound.y = base -> view_bound.x
		* ((float)base -> framebuffer -> height
			/ (float)base -> framebuffer -> width);
	rt_decull(base);
	rt_cull(base, base -> viewport.position);
	rt_generate_view_groups(base, base -> view_bound);
	rt_dispatch_render(base);
	rt_decull(base);
	rt_render_debug_text(base);
	ft_bzero(base -> view_groups, sizeof(t_rt_obj *)
		* ((base -> obj_count + 1)
			* base -> group_grid_length * base -> group_grid_length));
}
