/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_shape.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 17:50:32 by reriebsc          #+#    #+#             */
/*   Updated: 2025/10/08 19:18:38 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/minirt.h"

int	rt_parse_plane(t_rt_minirt *minirt, char **params, t_rt_obj *obj)
{
	int			i;
	t_rt_plane	*plane;

	i = 0;
	plane = ft_calloc(1, sizeof(t_rt_plane));
	if (plane == NULL)
		return (1);
	obj->equation = plane;
	while (params && params[++i])
	{
		if (i == 1 && rt_vectore_parse(params[i], &plane->position))
			return (rt_error_parsing(ERR_INV_NB_CORD, minirt, minirt->line));
		if (i == 2 && rt_vectore_parse(params[i], &plane->matrix.z))
			return (rt_error_parsing(ERR_INV_NB_ORIENT, minirt, minirt->line));
		if (i == 3 && rt_color_parse(params[i], &obj->color, &obj->color))
			return (rt_error_parsing(ERR_INV_NB_COLORS, minirt, minirt->line));
	}
	plane->matrix = float_m3_orientation(plane->matrix.z);
	plane->d = float_v3_scalar(plane->position, plane->matrix.z);
	return (0);
}

int	rt_sphere_parse(t_rt_minirt *minirt, char **params, t_rt_obj *obj)
{
	int			i;
	t_rt_sphere	*sphere;

	i = 0;
	sphere = ft_calloc(1, sizeof(t_rt_sphere));
	if (sphere == NULL)
		return (1);
	obj->equation = sphere;
	while (params && params[++i])
	{
		if (i == 1 && rt_vectore_parse(params[i], &sphere->position))
			return (rt_error_parsing(ERR_INV_NB_CORD, minirt, minirt->line));
		if (i == 2 && rt_float_parse(params[i], &sphere->radius_squared))
			return (rt_error_parsing(ERR_NOT_A_FLOAT, minirt, minirt->line));
		if (i == 3 && rt_color_parse(params[i], &obj->color, &obj->color))
			return (rt_error_parsing(ERR_INV_NB_COLORS, minirt, minirt->line));
	}
	sphere->radius_squared = (sphere->radius_squared / 2)
		* (sphere->radius_squared / 2);
	return (0);
}

int	rt_tube_parse(t_rt_minirt *minirt, char **params, t_rt_obj *obj)
{
	int			i;
	t_rt_tube	*tube;

	i = 0;
	tube = ft_calloc(1, sizeof(t_rt_tube));
	if (tube == NULL)
		return (1);
	obj->equation = tube;
	while (params && params[++i])
	{
		if (i == 1 && rt_vectore_parse(params[i], &tube->position))
			return (rt_error_parsing(ERR_INV_NB_CORD, minirt, minirt->line));
		if (i == 2 && rt_vectore_parse(params[i], &tube->orientation))
			return (rt_error_parsing(ERR_INV_NB_ORIENT, minirt, minirt->line));
		if (i == 3 && rt_float_parse(params[i], &tube->radius_squared))
			return (rt_error_parsing(ERR_NOT_A_FLOAT, minirt, minirt->line));
		if (i == 4 && rt_float_parse(params[i], &tube->height))
			return (rt_error_parsing(ERR_NOT_A_FLOAT, minirt, minirt->line));
		if (i == 5 && rt_color_parse(params[i], &obj->color, &obj->color))
			return (rt_error_parsing(ERR_INV_NB_COLORS, minirt, minirt->line));
	}
	tube->orientation = float_v3_normalize(tube->orientation);
	tube->radius_squared = pow(tube->radius_squared / 2, 2);
	tube->matrix = float_m3_transpose(float_m3_orientation(tube->orientation));
	return (tube->is_cylinder = false, 0);
}

int	rt_tube_parse_v2(t_rt_minirt *minirt, char **params, t_rt_obj *obj)
{
	int			i;
	t_rt_tube	*tube;

	i = 0;
	tube = ft_calloc(1, sizeof(t_rt_tube));
	if (tube == NULL)
		return (1);
	obj -> equation = tube;
	while (params && params[++i])
	{
		if (i == 1 && rt_vectore_parse(params[i], &tube->position))
			return (rt_error_parsing(ERR_INV_NB_CORD, minirt, minirt->line));
		if (i == 2 && rt_vectore_parse(params[i], &tube->orientation))
			return (rt_error_parsing(ERR_INV_NB_ORIENT, minirt, minirt->line));
		if (i == 3 && rt_float_parse(params[i], &tube->radius_squared))
			return (rt_error_parsing(ERR_NOT_A_FLOAT, minirt, minirt->line));
		if (i == 4 && rt_float_parse(params[i], &tube->height))
			return (rt_error_parsing(ERR_NOT_A_FLOAT, minirt, minirt->line));
		if (i == 5 && rt_color_parse(params[i], &obj->color, &obj->color))
			return (rt_error_parsing(ERR_INV_NB_COLORS, minirt, minirt->line));
	}
	tube->orientation = float_v3_normalize(tube->orientation);
	tube->radius_squared = pow(tube->radius_squared / 2, 2);
	tube->matrix = float_m3_transpose(float_m3_orientation(tube->orientation));
	return (tube->is_cylinder = true, 0);
}
