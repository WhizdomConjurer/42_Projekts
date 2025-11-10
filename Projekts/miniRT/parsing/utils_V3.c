/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_V3.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/14 12:31:15 by reriebsc          #+#    #+#             */
/*   Updated: 2025/10/07 18:58:48 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/minirt.h"

int	rt_skyfunktion_parse(t_rt_minirt *miniRT, char *line)
{
	char		**params;

	if (miniRT->get_sky_color != NULL)
		return (rt_error_parsing(ERR_INV_SK_PAR, miniRT, line));
	params = ft_split(line, ' ');
	if (array_length(params) != 2)
		return (rfa(params), rt_error_parsing(ERR_INVALID_SF_PARAMS,
				miniRT, line));
	if (ft_strncmp(params[1], "std_s", 5) == 0)
		return (rfa(params), miniRT->get_sky_color = standard_sky_color, 0);
	if (ft_strncmp(params[1], "d_asc", 5) == 0)
		return (rfa(params), miniRT->get_sky_color = direction_as_color, 0);
	if (ft_strncmp(params[1], "e_day", 5) == 0)
		return (rfa(params), miniRT->get_sky_color = earth_day, 0);
	if (ft_strncmp(params[1], "e_ngt", 5) == 0)
		return (rfa(params), miniRT->get_sky_color = earth_night, 0);
	return (rfa(params), 1);
}

int	rt_parse_nor_offset(char *str, t_rt_obj *obj)
{
	if (ft_strncmp(str, "std_n", 5) == 0)
		return (obj->get_normal_offset = standard_normal, 0);
	if (ft_strncmp(str, "water", 5) == 0)
		return (obj->get_normal_offset = water_normal, 0);
	return (1);
}

int	rt_parse_msc(char *str, t_rt_obj *obj)
{
	char	**params;
	size_t	param_index;

	params = ft_split(str, ',');
	if (params == NULL)
		return (0);
	obj -> miscellaneous_count = array_length(params);
	obj -> miscellaneous = malloc(sizeof(float) * obj -> miscellaneous_count);
	if (obj -> miscellaneous != NULL)
		return (rfa(params), 0);
	param_index = 0;
	while (param_index < obj -> miscellaneous_count)
	{
		obj -> miscellaneous[param_index] = rt_atof(params[param_index]);
		param_index++;
	}
	return (rfa(params), 1);
}
