/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_parse_V2.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/04 11:46:44 by reriebsc          #+#    #+#             */
/*   Updated: 2025/10/08 16:36:33 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/minirt.h"
#define RT_TEX_INIT_CAP 16

int	init_tex_arrays(t_rt_minirt *rt, size_t cap)
{
	size_t	i;

	rt->texture_paths = malloc(sizeof(char *) * cap);
	rt->textures = malloc(sizeof(mlx_texture_t *) * cap);
	if (!rt->texture_paths || !rt->textures)
		return (0);
	i = 0;
	while (i < cap)
	{
		rt->texture_paths[i] = NULL;
		rt->textures[i] = NULL;
		i++;
	}
	rt->texture_cap = cap;
	return (1);
}

int	expand_tex_arrays(t_rt_minirt *rt)
{
	size_t			i;
	size_t			new_cap;
	char			**paths;
	mlx_texture_t	**tex;

	new_cap = rt->texture_cap * 2;
	paths = ft_realloc(rt->texture_paths, sizeof(char *) * rt->texture_cap,
			sizeof(char *) * new_cap);
	tex = ft_realloc(rt->textures, sizeof(mlx_texture_t *) * rt->texture_cap,
			sizeof(mlx_texture_t *) * new_cap);
	if (!paths || !tex)
		return (0);
	i = rt->texture_cap;
	while (i < new_cap)
	{
		paths[i] = NULL;
		tex[i] = NULL;
		i++;
	}
	rt->texture_paths = paths;
	rt->textures = tex;
	rt->texture_cap = new_cap;
	return (1);
}

int	ensure_tex_storage(t_rt_minirt *rt)
{
	if (!rt)
		return (0);
	if (rt->texture_cap == 0)
		return (init_tex_arrays(rt, RT_TEX_INIT_CAP));
	if (rt->texture_count < rt->texture_cap)
		return (1);
	return (expand_tex_arrays(rt));
}
