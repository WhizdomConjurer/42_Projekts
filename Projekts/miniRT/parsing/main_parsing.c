/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_parsing.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 17:03:16 by reriebsc          #+#    #+#             */
/*   Updated: 2025/10/08 19:31:14 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/minirt.h"

/* ===== helpers_shape_parse.c ===== */

static int	rt_dispatch_shape_parse(t_rt_minirt *minirt, t_rt_obj_enum id,
		char **params, t_rt_obj *obj)
{
	if (id == RT_OBJECT_PLANE)
		return (rt_parse_plane(minirt, params, obj));
	if (id == RT_OBJECT_SPHERE)
		return (rt_sphere_parse(minirt, params, obj));
	if (id == RT_OBJECT_CYLINDER)
		return (rt_tube_parse_v2(minirt, params, obj));
	if (id == RT_OBJECT_TUBE)
		return (rt_tube_parse(minirt, params, obj));
	if (id == RT_OBJECT_CIRCLE)
		return (rt_circle_parse(minirt, params, obj));
	if (id == RT_OBJECT_TRIANGLE)
		return (rt_triangle_parse(minirt, params, obj));
	if (id == RT_OBJECT_POLYGON)
		return (rt_plg_parse(minirt, params, obj));
	if (id == RT_OBJECT_TORUS)
		return (rt_torus_parse(minirt, params, obj));
	if (id == RT_OBJECT_PARABOLOID)
		return (rt_paraleloid_parse(minirt, params, obj));
	return (rt_error_parsing(ERR_INVALID_OBJECT, minirt, minirt->line));
}

static int	rt_parse_shape(t_rt_minirt *miniRT, char *line,
		t_rt_obj_enum id, int nb_params)
{
	t_rt_obj	*obj;
	char		**params;
	int			err;

	params = ft_split(line, ' ');
	if (!params || array_length(params) < nb_params)
		return (rfa(params), rt_error_parsing(ERR_INV_NP_PAR,
				miniRT, line));
	obj = rt_build_obj(id, miniRT);
	if (!obj)
		return (rfa(params), 1);
	err = rt_dispatch_shape_parse(miniRT, id, params, obj);
	if (!err)
		err = rt_handle_extras(miniRT, obj, params, nb_params);
	rfa(params);
	if (err)
		return (1);
	return (0);
}

static int	rt_try_parse_object(t_rt_minirt *miniRT, char *line)
{
	if (ft_strncmp(line, "plg", 3) == 0 && ft_isspace(line[3]))
		return (rt_parse_shape(miniRT, line, RT_OBJECT_POLYGON, PARAMS_PLG));
	if (ft_strncmp(line, "pl", 2) == 0 && ft_isspace(line[2]))
		return (rt_parse_shape(miniRT, line, RT_OBJECT_PLANE, PARAMS_PLANE));
	if (ft_strncmp(line, "sp", 2) == 0 && ft_isspace(line[2]))
		return (rt_parse_shape(miniRT, line, RT_OBJECT_SPHERE, PARAMS_SPHERE));
	if (ft_strncmp(line, "cy", 2) == 0 && ft_isspace(line[2]))
		return (rt_parse_shape(miniRT, line, RT_OBJECT_CYLINDER,
				PARAMS_CYLINDER));
	if (ft_strncmp(line, "tb", 2) == 0 && ft_isspace(line[2]))
		return (rt_parse_shape(miniRT, line, RT_OBJECT_TUBE,
				PARAMS_TUBE));
	if (ft_strncmp(line, "pb", 2) == 0 && ft_isspace(line[2]))
		return (rt_parse_shape(miniRT, line, RT_OBJECT_PARABOLOID,
				PARAMS_PARABOLOID));
	if (ft_strncmp(line, "cr", 2) == 0 && ft_isspace(line[2]))
		return (rt_parse_shape(miniRT, line, RT_OBJECT_CIRCLE, PARAMS_CIRCLE));
	if (ft_strncmp(line, "tr", 2) == 0 && ft_isspace(line[2]))
		return (rt_parse_shape(miniRT, line, RT_OBJECT_TRIANGLE,
				PARAMS_TRIANGLE));
	if (ft_strncmp(line, "to", 2) == 0 && ft_isspace(line[2]))
		return (rt_parse_shape(miniRT, line, RT_OBJECT_TORUS,
				PARAMS_TORUS));
	return (-1);
}

static int	rt_try_parse_scene_item(t_rt_minirt *miniRT, char *line)
{
	if (ft_strncmp(line, "A", 1) == 0 && ft_isspace(line[1]))
		return (rt_ambient_parse(miniRT, line));
	if (ft_strncmp(line, "C", 1) == 0 && ft_isspace(line[1]))
		return (rt_cam_parse(miniRT, line, 0));
	if (ft_strncmp(line, "L", 1) == 0 && ft_isspace(line[1]))
		return (rt_light_parse(miniRT, line));
	if (ft_strncmp(line, "SF", 2) == 0 && ft_isspace(line[2]))
		return (rt_skyfunktion_parse(miniRT, line));
	return (-1);
}

int	rt_main_parse(char *line, t_rt_minirt *miniRT)
{
	int	r;

	r = rt_try_parse_object(miniRT, line);
	if (r != -1)
		return (r);
	r = rt_try_parse_scene_item(miniRT, line);
	if (r != -1)
		return (r);
	printf("Ther is an unexpectet Error in Line: %d", miniRT->l_nbr);
	return (1);
}
