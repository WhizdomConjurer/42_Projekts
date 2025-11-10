/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_V1.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 17:15:58 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/27 13:36:09 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/minirt.h"
#include "../render/objects.h"
#include <stdlib.h>
#include <string.h>

void	rfa(char **arr)
{
	int	i;

	i = 0;
	if (arr == NULL)
		return ;
	while (arr[i])
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}

int	array_length(char **arr)
{
	int	i;

	i = 0;
	if (arr == NULL)
		return (0);
	while (arr[i])
		i++;
	return (i);
}

int	rt_vectore_parse(char *str, t_float_v3 *vect)
{
	int		i;
	int		ret;
	char	**nbr;

	i = -1;
	ret = 0;
	nbr = ft_split(str, ',');
	while (nbr && nbr[++i])
		if (!rt_float(nbr[i]))
			ret = 1;
	if (array_length(nbr) != 3)
		ret = 1;
	else
	{
		vect->x = rt_atof(nbr[0]);
		vect->y = rt_atof(nbr[1]);
		vect->z = rt_atof(nbr[2]);
	}
	rfa(nbr);
	return (ret);
}

int	rt_float_parse(char *str, float *num)
{
	if (!rt_float(str))
		return (1);
	*num = rt_atof(str);
	return (0);
}

int	rt_ulong_parse(char *str, float *num)
{
	if (!rt_ulong(str))
		return (1);
	*num = (float)ft_atoi(str);
	return (0);
}
