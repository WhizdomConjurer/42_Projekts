/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_shape_v2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 16:25:53 by reriebsc          #+#    #+#             */
/*   Updated: 2025/10/08 19:21:20 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/minirt.h"

int	rt_circle_parse(t_rt_minirt *minirt, char **params, t_rt_obj *obj)
{
	int			i;
	t_rt_circle	*cr;

	cr = ft_calloc(1, sizeof(t_rt_circle));
	if (cr == NULL)
		return (1);
	obj->equation = cr;
	i = 0;
	while (params && params[++i])
	{
		if (i == 1 && rt_vectore_parse(params[i], &cr->plane.position))
			return (rt_error_parsing(ERR_INV_NB_CORD, minirt, minirt->line));
		if (i == 2 && rt_vectore_parse(params[i], &cr->plane.matrix.z))
			return (rt_error_parsing(ERR_INV_NB_ORIENT, minirt, minirt->line));
		if (i == 3 && rt_float_parse(params[i], &cr->radius_squared))
			return (rt_error_parsing(ERR_NOT_A_FLOAT, minirt, minirt->line));
		if (i == 4 && rt_color_parse(params[i], &obj->color, &obj->color))
			return (rt_error_parsing(ERR_INV_NB_COLORS, minirt, minirt->line));
	}
	cr->radius_squared = (cr->radius_squared / 2) * (cr->radius_squared / 2);
	cr->plane.matrix = float_m3_orientation(cr->plane.matrix.z);
	cr->plane.d = float_v3_scalar(cr->plane.position, cr->plane.matrix.z);
	return (0);
}

int	rt_triangle_parse(t_rt_minirt *minirt, char **params, t_rt_obj *obj)
{
	int				i;
	t_rt_polygon	*tr;

	i = 0;
	tr = ft_calloc(1, sizeof(t_rt_polygon));
	if (tr == NULL)
		return (1);
	obj->equation = tr;
	while (params && params[++i])
	{
		if (i == 1 && rt_vectore_parse(params[i], &tr->plane.position))
			return (rt_error_parsing(ERR_INV_NB_CORD, minirt, minirt->line));
		if (i == 2 && rt_vectore_parse(params[i], &tr->tension_a))
			return (rt_error_parsing(ERR_INV_NB_CORD, minirt, minirt->line));
		if (i == 3 && rt_vectore_parse(params[i], &tr->tension_b))
			return (rt_error_parsing(ERR_INV_NB_CORD, minirt, minirt->line));
		if (i == 4 && rt_color_parse(params[i], &obj->color, &obj->color))
			return (rt_error_parsing(ERR_INV_NB_COLORS, minirt, minirt->line));
	}
	tr->tension_a = float_v3_sub(tr->tension_a, tr->plane.position);
	tr->tension_b = float_v3_sub(tr->tension_b, tr->plane.position);
	tr->plane.matrix.z = float_v3_cross(tr->tension_a, tr->tension_b);
	tr->plane.d = float_v3_scalar(tr->plane.position, tr->plane.matrix.z);
	tr->plane.matrix = float_m3_orientation(tr->plane.matrix.z);
	return (tr->is_parallelogram = false, 0);
}

int	rt_plg_parse(t_rt_minirt *minirt, char **params, t_rt_obj *obj)
{
	int				i;
	t_rt_polygon	*plg;

	i = 0;
	plg = ft_calloc(1, sizeof(t_rt_polygon));
	if (plg == NULL)
		return (1);
	obj->equation = plg;
	while (params && params[++i])
	{
		if (i == 1 && rt_vectore_parse(params[i], &plg->plane.position))
			return (rt_error_parsing(ERR_INV_NB_CORD, minirt, minirt->line));
		if (i == 2 && rt_vectore_parse(params[i], &plg->tension_a))
			return (rt_error_parsing(ERR_INV_NB_CORD, minirt, minirt->line));
		if (i == 3 && rt_vectore_parse(params[i], &plg->tension_b))
			return (rt_error_parsing(ERR_INV_NB_CORD, minirt, minirt->line));
		if (i == 4 && rt_color_parse(params[i], &obj->color, &obj->color))
			return (rt_error_parsing(ERR_INV_NB_COLORS, minirt, minirt->line));
	}
	plg->tension_a = float_v3_sub(plg->tension_a, plg->plane.position);
	plg->tension_b = float_v3_sub(plg->tension_b, plg->plane.position);
	plg->plane.matrix.z = float_v3_cross(plg->tension_a, plg->tension_b);
	plg->plane.matrix = float_m3_orientation(plg->plane.matrix.z);
	plg->plane.d = float_v3_scalar(plg->plane.position, plg->plane.matrix.z);
	return (plg->is_parallelogram = true, 0);
}

int	parse_extra_params(t_rt_minirt *minirt, t_rt_obj *obj, char **params, int i)
{
	while (params && params[++i])
	{
		if (ft_strncmp(params[i], "spc", 3) == 0
			&& rt_specular_parse(params[i] + 4, obj))
			return (rt_error_parsing(ERR_INV_SPEC_PAR, minirt, minirt->line));
		if (ft_strncmp(params[i], "mir", 3) == 0
			&& rt_float_parse(params[i] + 4, &obj->mirror))
			return (rt_error_parsing(ERR_NOT_A_FLOAT, minirt, minirt->line));
		if (ft_strncmp(params[i], "cfc", 3) == 0
			&& rt_colorfunktion_parse(params[i] + 4, obj))
			return (rt_error_parsing(ERR_INV_CFC_PAR, minirt, minirt->line));
		if (ft_strncmp(params[i], "bum", 3) == 0
			&& rt_parse_bump(params[i] + 4, obj, minirt))
			return (rt_error_parsing(ERR_INV_BUMP_PAR, minirt, minirt->line));
		if (ft_strncmp(params[i], "txm", 3) == 0
			&& rt_parse_texture(params[i] + 4, obj, minirt))
			return (rt_error_parsing(ERR_INV_TEXT_PAR, minirt, minirt->line));
		if (ft_strncmp(params[i], "nos", 3) == 0
			&& rt_parse_nor_offset(params[i] + 4, obj))
			return (rt_error_parsing(ERR_INV_NO_PAR, minirt, minirt->line));
		if (ft_strncmp(params[i], "msc", 3) == 0
			&& rt_parse_msc(params[i] + 4, obj))
			return (rt_error_parsing(ERR_INV_MSC_PAR, minirt, minirt->line));
	}
	return (0);
}

int	rt_handle_extras(t_rt_minirt *minirt, t_rt_obj *obj, char **params,
	int nb_params)
{
	if (array_length(params) > nb_params)
		return (parse_extra_params(minirt, obj, params, nb_params - 1));
	return (0);
}
