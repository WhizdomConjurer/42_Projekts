/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_stuff.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/14 12:00:55 by reriebsc          #+#    #+#             */
/*   Updated: 2025/10/07 18:24:24 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/minirt.h"

void	free_objects(t_rt_minirt *rt, t_rt_obj **objects)
{
	size_t	i;

	if (!rt || !objects || !*objects)
		return ;
	i = 0;
	while (i < rt->obj_count)
	{
		free((*objects)[i].equation);
		free((*objects)[i].miscellaneous);
		i++;
	}
	free(*objects);
	*objects = NULL;
	rt->obj_count = 0;
}

void	free_lights(t_rt_light **lights)
{
	if (!lights || !*lights)
		return ;
	free(*lights);
	*lights = NULL;
}

void	rt_free(t_rt_minirt *miniRT)
{
	if (miniRT->lights)
	{
		rt_free_light_groups(miniRT);
		free_lights(&miniRT->lights);
		miniRT->light_count = 0;
	}
	if (miniRT->objects)
		free_objects(miniRT, &miniRT->objects);
	free(miniRT->bare_colors);
	miniRT->bare_colors = NULL;
	free(miniRT->view_groups);
	if (miniRT -> font_texture != NULL)
		mlx_delete_texture(miniRT -> font_texture);
	rt_free_textures(miniRT);
}

void	rt_clear(t_rt_minirt *miniRT)
{
	if (miniRT->framebuffer)
		mlx_delete_image(miniRT->instance, miniRT->framebuffer);
	if (miniRT->instance)
		mlx_terminate(miniRT->instance);
	rt_free(miniRT);
	exit(0);
}

void	rt_free_textures(t_rt_minirt *rt)
{
	size_t	i;

	if (!rt)
		return ;
	i = 0;
	while (i < rt->texture_count)
	{
		if (rt->textures && rt->textures[i])
			mlx_delete_texture(rt->textures[i]);
		if (rt->texture_paths && rt->texture_paths[i])
			free(rt->texture_paths[i]);
		i++;
	}
	free(rt->textures);
	free(rt->texture_paths);
	rt->textures = NULL;
	rt->texture_paths = NULL;
	rt->texture_count = 0;
	rt->texture_cap = 0;
}
