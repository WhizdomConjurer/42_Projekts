/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   light_groups.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 21:13:12 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/06 17:29:51 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "grouping.h"
#include "../render/occlusion_culling/occlusion_culling.h"
#include "../libft_extend/libft.h"
#include "../math/uint32_v2.h"
#include <stdlib.h>
#include <math.h>

static void	generate_planes(t_rt_plane *planes, t_float_v3 position,
		t_float_v2 direction, t_float_m3 matrix)
{
	t_float_v3	directions[4];

	directions[0] = float_m3_transform(matrix, (t_float_v3)
		{direction.x, direction.y, 1});
	directions[1] = float_m3_transform(matrix, (t_float_v3)
		{direction.x + RT_LIGHT_GROUP_INCREMENT, direction.y, 1});
	directions[2] = float_m3_transform(matrix, (t_float_v3)
		{direction.x, direction.y + RT_LIGHT_GROUP_INCREMENT, 1});
	directions[3] = float_m3_transform(matrix, (t_float_v3)
		{direction.x + RT_LIGHT_GROUP_INCREMENT,
			direction.y + RT_LIGHT_GROUP_INCREMENT, 1});
	planes[0] = rt_generate_sparse_plane(
			position, directions[0], directions[1]);
	planes[1] = rt_generate_sparse_plane(
			position, directions[3], directions[2]);
	planes[2] = rt_generate_sparse_plane(
			position, directions[2], directions[0]);
	planes[3] = rt_generate_sparse_plane(
			position, directions[1], directions[3]);
}

static size_t	generate_light_group(
		t_rt_minirt *base, t_rt_plane *planes, t_rt_obj **group)
{
	size_t		group_size;
	size_t		object_index;
	t_rt_obj	*object;

	group_size = 0;
	object_index = 0;
	while (object_index < base -> obj_count)
	{
		object = base -> objects + object_index++;
		if (object -> culled)
			continue ;
		if (object -> type == RT_OBJECT_POLYGON)
		{
			if (!rt_is_polygon_in_group(object -> equation, planes))
				continue ;
		}
		else if (!rt_is_sphere_in_group(rt_create_bounding_sphere(object),
				planes))
			continue ;
		if (group != NULL)
			group[group_size] = object;
		group_size++;
	}
	return (group_size);
}

static bool	generate_light_group_grid(t_rt_minirt *base,
		t_rt_light *light, t_float_m3 matrix, size_t group_index)
{
	t_uint32_v2	group_position;
	t_float_v2	light_position;
	t_rt_plane	planes[4];

	group_position = (t_uint32_v2){0, 0};
	light_position = (t_float_v2){-1, -1};
	group_index *= RT_LIGHT_GROUP_GRID_LENGTH * RT_LIGHT_GROUP_GRID_LENGTH;
	while (group_position.y < RT_LIGHT_GROUP_GRID_LENGTH)
	{
		generate_planes(planes, light -> position, light_position, matrix);
		light -> groups[group_index] = ft_calloc(sizeof(t_rt_obj *),
				generate_light_group(base, planes, NULL) + 1);
		if (light -> groups[group_index] == NULL)
			return (false);
		generate_light_group(base, planes, light -> groups[group_index++]);
		light_position.x += RT_LIGHT_GROUP_INCREMENT;
		if (++group_position.x < RT_LIGHT_GROUP_GRID_LENGTH)
			continue ;
		light_position.x = -1;
		light_position.y += RT_LIGHT_GROUP_INCREMENT;
		group_position.x = 0;
		group_position.y++;
	}
	return (true);
}

void	rt_free_light_groups(t_rt_minirt *base)
{
	size_t	light_index;
	size_t	group_index;

	light_index = 0;
	while (light_index < base -> light_count)
	{
		group_index = 0;
		while (group_index < RT_LIGHT_GROUP_COUNT)
		{
			free(base -> lights[light_index].groups[group_index]);
			group_index++;
		}
		light_index++;
	}
}

bool	rt_generate_light_groups(t_rt_minirt *base)
{
	size_t		light_index;
	t_rt_light	*light;

	light_index = 0;
	while (light_index < base -> light_count)
	{
		light = base -> lights + light_index;
		rt_cull(base, light -> position);
		if (generate_light_group_grid(base, light, float_m3_orientation(
					(t_float_v3){1, 0, 0}), 0)
			+ generate_light_group_grid(base, light, float_m3_orientation(
					(t_float_v3){-1, 0, 0}), 1)
			+ generate_light_group_grid(base, light, float_m3_orientation(
					(t_float_v3){0, 1, 0}), 2)
			+ generate_light_group_grid(base, light, float_m3_orientation(
					(t_float_v3){0, -1, 0}), 3)
			+ generate_light_group_grid(base, light, float_m3_orientation(
					(t_float_v3){0, 0, 1}), 4)
			+ generate_light_group_grid(base, light, float_m3_orientation(
					(t_float_v3){0, 0, -1}), 5) != 6)
			return (rt_free_light_groups(base), false);
		rt_decull(base);
		light_index++;
	}
	return (true);
}
