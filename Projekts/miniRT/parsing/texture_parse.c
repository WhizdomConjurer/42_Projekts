/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_parse.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/03 11:24:42 by reriebsc          #+#    #+#             */
/*   Updated: 2025/10/08 16:25:00 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/minirt.h"

#define RT_TEX_INIT_CAP 16

int	same_path(const char *a, const char *b)
{
	size_t	i;

	if (!a || !b)
		return (0);
	i = 0;
	while (a[i] && b[i])
	{
		if (a[i] != b[i])
			return (0);
		i++;
	}
	return (a[i] == b[i]);
}

static int	cache_find_tex_index(char *param, t_rt_minirt *rt, size_t *out)
{
	size_t	i;

	i = 0;
	while (i < rt->texture_count)
	{
		if (same_path(param, rt->texture_paths[i]))
		{
			*out = i;
			return (1);
		}
		i++;
	}
	return (0);
}

static void	load_new_texture(t_rt_minirt *rt, t_rt_obj *obj, char *param)
{
	size_t			idx;
	mlx_texture_t	*tex;
	char			*dup;

	dup = ft_strdup(param);
	if (!dup)
		return ;
	tex = mlx_load_png(param);
	if (!tex)
		return (free(dup));
	if (!ensure_tex_storage(rt))
	{
		mlx_delete_texture(tex);
		free(dup);
		return ;
	}
	idx = rt->texture_count;
	rt->texture_paths[idx] = dup;
	rt->textures[idx] = tex;
	obj->color_texture = tex;
	rt->texture_count++;
}

static void	check_texture(char *param, t_rt_obj *obj, t_rt_minirt *rt)
{
	size_t	idx;

	if (!rt || !obj || !param)
		return ;
	if (!ensure_tex_storage(rt))
		return ;
	if (cache_find_tex_index(param, rt, &idx))
	{
		obj->color_texture = rt->textures[idx];
		return ;
	}
	load_new_texture(rt, obj, param);
}

int	rt_parse_texture(char *param, t_rt_obj *obj, t_rt_minirt *rt)
{
	if (!param || !obj || !rt)
		return (1);
	if (is_invalid_pngfile(param))
		return (1);
	check_texture(param, obj, rt);
	return (0);
}
