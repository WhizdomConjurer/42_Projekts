/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   nm_parsing.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 16:22:31 by reriebsc          #+#    #+#             */
/*   Updated: 2025/10/08 16:27:58 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/minirt.h"
#define RT_NOR_INIT_CAP 16

int	is_invalid_pngfile(char *path)
{
	int	fd;
	int	len;

	len = ft_strlen(path) - 4;
	if (len < 5 || ft_strncmp(path + len, ".png", 4) != 0)
		return (1);
	fd = open(path, O_RDONLY);
	if (fd == -1)
		return (1);
	close(fd);
	return (0);
}

static int	cache_find_nor_index(char *param, t_rt_minirt *rt, size_t *out)
{
	size_t	i;

	i = 0;
	while (i < rt->normal_count)
	{
		if (same_path(param, rt->normal_map_paths[i]))
		{
			*out = i;
			return (1);
		}
		i++;
	}
	return (0);
}

static void	load_new_normal(t_rt_minirt *rt, t_rt_obj *obj, char *param)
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
	if (!ensure_nor_storage(rt))
	{
		mlx_delete_texture(tex);
		free(dup);
		return ;
	}
	idx = rt->normal_count;
	rt->normal_map_paths[idx] = dup;
	rt->normal_maps[idx] = tex;
	obj->bump_texture = tex;
	rt->normal_count++;
}

static void	check_normal(char *param, t_rt_obj *obj, t_rt_minirt *rt)
{
	size_t	idx;

	if (!rt || !obj || !param)
		return ;
	if (!ensure_nor_storage(rt))
		return ;
	if (cache_find_nor_index(param, rt, &idx))
	{
		obj->bump_texture = rt->normal_maps[idx];
		return ;
	}
	load_new_normal(rt, obj, param);
}

int	rt_parse_bump(char *param, t_rt_obj *obj, t_rt_minirt *rt)
{
	if (!param || !obj || !rt)
		return (1);
	if (is_invalid_pngfile(param))
		return (1);
	check_normal(param, obj, rt);
	return (0);
}
