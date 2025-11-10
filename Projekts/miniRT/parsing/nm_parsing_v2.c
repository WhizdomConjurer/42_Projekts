/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   nm_parsing_v2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 16:25:59 by reriebsc          #+#    #+#             */
/*   Updated: 2025/10/08 16:27:55 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/minirt.h"
#define RT_NOR_INIT_CAP 16

int	expand_nor_arrays(t_rt_minirt *rt)
{
	size_t			i;
	size_t			new_cap;
	char			**paths;
	mlx_texture_t	**tex;

	new_cap = rt->normal_cap * 2;
	paths = ft_realloc(rt->normal_map_paths, sizeof(char *) * rt->normal_cap,
			sizeof(char *) * new_cap);
	tex = ft_realloc(rt->normal_maps, sizeof(mlx_texture_t *) * rt->normal_cap,
			sizeof(mlx_texture_t *) * new_cap);
	if (!paths || !tex)
		return (0);
	i = rt->normal_cap;
	while (i < new_cap)
	{
		paths[i] = NULL;
		tex[i] = NULL;
		i++;
	}
	rt->normal_map_paths = paths;
	rt->normal_maps = tex;
	rt->normal_cap = new_cap;
	return (1);
}

int	init_nor_arrays(t_rt_minirt *rt, size_t cap)
{
	size_t	i;

	rt->normal_map_paths = malloc(sizeof(char *) * cap);
	rt->normal_maps = malloc(sizeof(mlx_texture_t *) * cap);
	if (!rt->normal_map_paths || !rt->normal_maps)
		return (0);
	i = 0;
	while (i < cap)
	{
		rt->normal_map_paths[i] = NULL;
		rt->normal_maps[i] = NULL;
		i++;
	}
	rt->normal_cap = cap;
	return (1);
}

int	ensure_nor_storage(t_rt_minirt *rt)
{
	if (!rt)
		return (0);
	if (rt->normal_cap == 0)
		return (init_nor_arrays(rt, RT_NOR_INIT_CAP));
	if (rt->normal_count < rt->normal_cap)
		return (1);
	return (expand_nor_arrays(rt));
}
