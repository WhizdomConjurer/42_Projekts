/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   obj_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 18:09:42 by reriebsc          #+#    #+#             */
/*   Updated: 2025/10/08 11:53:29 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/minirt.h"

void	*ft_realloc(void *ptr, size_t old_size, size_t new_size)
{
	void	*new_mem;
	size_t	copy_size;

	if (new_size == 0)
	{
		free(ptr);
		return (NULL);
	}
	new_mem = malloc(new_size);
	if (!new_mem)
		return (NULL);
	if (ptr)
	{
		if (old_size < new_size)
			copy_size = old_size;
		else
			copy_size = new_size;
		ft_memcpy(new_mem, ptr, copy_size);
		free(ptr);
	}
	return (new_mem);
}

static t_rt_obj	*append_blank_object(t_rt_minirt *rt)
{
	size_t		old_size;
	size_t		new_size;
	t_rt_obj	*new_arr;
	t_rt_obj	*obj;

	if (rt->obj_count == SIZE_MAX)
		return (NULL);
	if (rt->obj_count + 1 > SIZE_MAX / sizeof(t_rt_obj))
		return (NULL);
	old_size = rt->obj_count * sizeof(t_rt_obj);
	new_size = (rt->obj_count + 1) * sizeof(t_rt_obj);
	new_arr = ft_realloc(rt->objects, old_size, new_size);
	if (!new_arr)
		return (NULL);
	rt->objects = new_arr;
	obj = &rt->objects[rt->obj_count];
	ft_memset(obj, 0, sizeof(*obj));
	rt->obj_count++;
	return (obj);
}

t_rt_obj	*rt_build_obj(t_rt_obj_enum id, t_rt_minirt *rt)
{
	t_rt_obj	*obj;

	if (id == RT_OBJECT_CYLINDER)
		id = RT_OBJECT_TUBE;
	if (id == RT_OBJECT_TRIANGLE)
		id = RT_OBJECT_POLYGON;
	obj = append_blank_object(rt);
	if (!obj)
		return (NULL);
	obj->type = id;
	obj->specular_exponent = SPECULAR_N;
	obj->specular_factor = SPECULAR_KV;
	obj->mirror = MIRROR;
	obj->get_color = standard_color;
	obj->get_normal_offset = standard_normal;
	return (obj);
}
