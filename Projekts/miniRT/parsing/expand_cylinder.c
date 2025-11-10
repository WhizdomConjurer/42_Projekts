/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_cylinder.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/14 16:16:50 by reriebsc          #+#    #+#             */
/*   Updated: 2025/10/07 17:03:03 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/minirt.h"

static int	rt_create_and_attach_caps(t_rt_minirt *miniRT,
	size_t src_index, const t_rt_tube *tube)
{
	t_rt_circle	*c0;
	t_rt_circle	*c1;
	t_rt_obj	*o;

	c0 = malloc(sizeof(*c0));
	c1 = malloc(sizeof(*c1));
	if (!c0 || !c1)
		return (free(c0), free(c1), 0);
	c0->plane.position = tube->position;
	c0->plane.matrix = float_m3_orientation(tube->orientation);
	c0->plane.d = float_v3_scalar(tube->position, c0->plane.matrix.z);
	c0->radius_squared = tube->radius_squared;
	*c1 = *c0;
	c1->plane.position = float_v3_add(
			c1->plane.position,
			float_v3_bmul(float_v3_normalize(tube->orientation), tube->height));
	c1->plane.d = float_v3_scalar(c1->plane.position, c1->plane.matrix.z);
	o = rt_build_obj(RT_OBJECT_CIRCLE, miniRT);
	*o = miniRT->objects[src_index];
	o->type = RT_OBJECT_CIRCLE;
	o->equation = c0;
	o = rt_build_obj(RT_OBJECT_CIRCLE, miniRT);
	*o = miniRT->objects[src_index];
	o->type = RT_OBJECT_CIRCLE;
	return (o->equation = c1, 1);
}

void	rt_expand_cylinders(t_rt_minirt *miniRT)
{
	size_t		i;
	t_rt_obj	*obj;
	t_rt_tube	*tube;

	i = 0;
	while (i < miniRT->obj_count)
	{
		obj = miniRT->objects + i++;
		if (obj->type != RT_OBJECT_TUBE)
			continue ;
		tube = (t_rt_tube *)obj->equation;
		if (tube && tube->is_cylinder)
			(void)rt_create_and_attach_caps(miniRT, i - 1, tube);
	}
}
