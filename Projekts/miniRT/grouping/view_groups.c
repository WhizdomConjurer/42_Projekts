/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   view_groups.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/18 10:45:42 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/04 12:26:05 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft_extend/libft.h"
#include "../common.h"
#include "grouping.h"
#include "../math/uint32_v2.h"
#include <stdlib.h>

static void	generate_directions(t_float_v3 *directions,
	t_float_v2 direction, t_float_v2 view_increment, t_float_m3 matrix)
{
	directions[0] = float_m3_transform(matrix, (t_float_v3)
		{direction.x, direction.y, 1});
	directions[1] = float_m3_transform(matrix, (t_float_v3)
		{direction.x + view_increment.x, direction.y, 1});
	directions[2] = float_m3_transform(matrix, (t_float_v3)
		{direction.x, direction.y + view_increment.y, 1});
	directions[3] = float_m3_transform(matrix, (t_float_v3)
		{direction.x + view_increment.x, direction.y + view_increment.y, 1});
}

static void	generate_planes(t_rt_plane *planes, t_float_v3 *directions,
	t_float_v3 position)
{
	planes[0] = rt_generate_sparse_plane(
			position, directions[0], directions[1]);
	planes[1] = rt_generate_sparse_plane(
			position, directions[3], directions[2]);
	planes[2] = rt_generate_sparse_plane(
			position, directions[2], directions[0]);
	planes[3] = rt_generate_sparse_plane(
			position, directions[1], directions[3]);
}

static void	generate_view_group(t_rt_minirt *base, t_rt_obj **group,
	t_float_v3 *directions, t_rt_plane *planes)
{
	size_t		object_index;
	t_rt_obj	*object;

	object_index = 0;
	while (object_index < base -> obj_count)
	{
		object = base -> objects + object_index++;
		if (object -> culled)
			continue ;
		if (object -> type == RT_OBJECT_PLANE)
		{
			if (rt_is_plane_in_view_group(
					object -> equation, &base -> viewport, directions))
				*(group++) = object;
		}
		else if (object -> type == RT_OBJECT_POLYGON)
		{
			if (rt_is_polygon_in_group(object -> equation, planes))
				*(group++) = object;
		}
		else if (rt_is_sphere_in_group(rt_create_bounding_sphere(object),
				planes))
			*(group++) = object;
	}
}

void	rt_generate_view_groups(t_rt_minirt *base, t_float_v2 view_bound)
{
	const t_float_v2	view_increment = float_v2_bmul(
			float_v2_bdiv(view_bound, (float)base -> group_grid_length), 2);
	t_float_v3			directions[4];
	t_rt_plane			planes[5];
	t_float_v2			view_position;
	t_uint32_v2			group_position;

	view_position = float_v2_bmul(view_bound, -1);
	group_position = (t_uint32_v2){0, 0};
	while (group_position.y < base -> group_grid_length)
	{
		generate_directions(directions, view_position, view_increment,
			base -> viewport.matrix);
		generate_planes(planes, directions, base -> viewport.position);
		generate_view_group(base, base -> view_groups + (base -> obj_count + 1)
			* (group_position.x + group_position.y
				* base -> group_grid_length), directions, planes);
		view_position.x += view_increment.x;
		if (++group_position.x < base -> group_grid_length)
			continue ;
		view_position.x = -view_bound.x;
		view_position.y += view_increment.y;
		group_position.x = 0;
		group_position.y++;
	}
}

bool	rt_allocate_view_groups(t_rt_minirt *base, uint32_t group_grid_length)
{
	t_rt_obj	**view_groups;

	group_grid_length = clamp(1, group_grid_length, 16777215);
	if (group_grid_length == base -> group_grid_length)
		return (true);
	view_groups = ft_calloc(sizeof(t_rt_obj *),
			group_grid_length * group_grid_length * (base -> obj_count + 1));
	if (view_groups == NULL)
		return (false);
	free(base -> view_groups);
	base -> group_grid_length = group_grid_length;
	base -> view_groups = view_groups;
	return (true);
}
