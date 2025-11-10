/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   torus_parse.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 15:34:30 by reriebsc          #+#    #+#             */
/*   Updated: 2025/10/04 09:16:46 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/minirt.h"
#include "../render/objects.h"

int	rt_torus_parse(t_rt_minirt *minirt, char **params, t_rt_obj *obj)
{
	int			i;
	t_rt_torus	*to;

	i = 0;
	to = ft_calloc(1, sizeof(t_rt_torus));
	while (params && params[++i])
	{
		if (i == 1 && rt_vectore_parse(params[i], &to->position))
			return (rt_error_parsing(ERR_INV_NB_CORD, minirt, minirt->line));
		if (i == 2 && rt_vectore_parse(params[i], &to->orientation))
			return (rt_error_parsing(ERR_INV_NB_CORD, minirt, minirt->line));
		if (i == 3 && rt_float_parse(params[i], &to->major_radius_squared))
			return (rt_error_parsing(ERR_INV_NB_CORD, minirt, minirt->line));
		if (i == 4 && rt_float_parse(params[i], &to->tube_radius_squared))
			return (rt_error_parsing(ERR_INV_NB_CORD, minirt, minirt->line));
		if (i == 5 && rt_color_parse(params[i], &obj->color, &obj->color))
			return (rt_error_parsing(ERR_INV_NB_COLORS, minirt, minirt->line));
	}
	to->orientation = float_v3_normalize(to->orientation);
	to->major_radius_squared = (to->major_radius_squared / 2)
		* (to->major_radius_squared / 2);
	to->tube_radius_squared = (to->tube_radius_squared / 2)
		* (to->tube_radius_squared / 2);
	to->matrix = float_m3_transpose(float_m3_orientation(to->orientation));
	return (obj->equation = to, 0);
}

int	rt_paraleloid_parse(t_rt_minirt *miniRT, char **params, t_rt_obj *obj)
{
	t_rt_paraboloid	*pbl;
	int				i;

	i = 0;
	pbl = ft_calloc(1, sizeof(t_rt_paraboloid));
	while (params && params[++i])
	{
		if (i == 1 && rt_vectore_parse(params[i], &pbl->position))
			return (rt_error_parsing(ERR_INV_NB_CORD, miniRT, miniRT->line));
		if (i == 2 && rt_vectore_parse(params[i], &pbl->orientation))
			return (rt_error_parsing(ERR_INV_NB_CORD, miniRT, miniRT->line));
		if (i == 3 && rt_float_parse(params[i], &pbl->open_factor))
			return (rt_error_parsing(ERR_INV_NB_CORD, miniRT, miniRT->line));
		if (i == 4 && rt_float_parse(params[i], &pbl->height))
			return (rt_error_parsing(ERR_INV_NB_CORD, miniRT, miniRT->line));
		if (i == 5 && rt_color_parse(params[i], &obj->color, &obj->color))
			return (rt_error_parsing(ERR_INV_NB_COLORS, miniRT, miniRT->line));
	}
	pbl->orientation = float_v3_normalize(pbl->orientation);
	pbl->matrix = float_m3_transpose(float_m3_orientation(pbl->orientation));
	obj->equation = pbl;
	return (0);
}
