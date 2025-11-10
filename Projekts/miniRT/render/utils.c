/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 09:53:41 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/07 19:05:22 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdint.h>
#include <math.h>
#include "utils.h"
#include "../math/uint32_v2.h"

float	clamp(float min, float val, float max)
{
	if (val < min)
		return (min);
	else if (val > max)
		return (max);
	else
		return (val);
}

void	rt_expand_ray(t_rt_ray *ray, float magnitude)
{
	ray -> support = float_v3_add(ray -> support,
			float_v3_bmul(ray -> direction, magnitude));
}
