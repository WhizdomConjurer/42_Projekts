/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   extra_features_parse.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 10:37:45 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/28 13:16:23 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/minirt.h"

int	rt_specular_parse(char *str, t_rt_obj *obj)
{
	char	**params;
	int		i;
	int		res;

	i = 0;
	res = 0;
	params = ft_split(str, ',');
	if (array_length(params) != 2)
		res = 1;
	while (params[i] && params[++i])
		if (!rt_float(params[i]))
			res = 1;
	obj->specular_factor = rt_atof(params[0]);
	obj->specular_exponent = rt_atof(params[1]);
	rfa(params);
	return (res);
}
