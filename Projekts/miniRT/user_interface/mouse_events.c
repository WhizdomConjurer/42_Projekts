/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse_events.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 22:24:18 by reriebsc          #+#    #+#             */
/*   Updated: 2025/10/04 12:19:04 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../render/objects.h"
#include "../MLX42/include/MLX42/MLX42.h"
#include <stdio.h>
#include <math.h>
#include "../render/utils.h"
#include "../Includes/minirt.h"

void	on_scroll(double xdelta, double ydelta, void *base_vd)
{
	t_rt_minirt *const	base = base_vd;

	if (ydelta > 0.0)
		base -> viewport.fov /= 1.1;
	if (ydelta < 0.0)
		base -> viewport.fov *= 1.1;
	base -> viewport.fov = clamp(12, base -> viewport.fov, 175);
	(void)xdelta;
}

t_rt_obj	*rt_get_closest_intersection(
			t_rt_obj *objects, size_t object_count, t_rt_ray *ray_pt);

void	on_click(mouse_key_t button, action_t action, modifier_key_t mods,
	void *base_vd)
{
	t_rt_minirt *const		base = base_vd;
	t_rt_viewport *const	viewport = &base -> viewport;
	t_rt_ray				ray;

	ray.support = viewport -> position;
	ray.direction = viewport -> matrix.z;
	if (rt_get_closest_intersection(
			base -> objects, base -> obj_count, &ray) == NULL)
		return ;
	if (button == MLX_MOUSE_BUTTON_LEFT && action == MLX_PRESS
		&& float_v3_length(float_v3_sub(viewport -> position, ray.support)) > 1)
		viewport -> position = float_v3_sub(ray.support, viewport -> matrix.z);
	(void)mods;
}
