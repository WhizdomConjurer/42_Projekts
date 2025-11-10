/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color_functions_2.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/05 19:27:10 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/08 19:05:12 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "objects.h"
#include "color_functions.h"

t_float_v4	terrain_height(const t_rt_obj *object, t_rt_ray ray)
{
	t_float_v3	sand_color;
	t_float_v2	position;

	sand_color = (t_float_v3){1.0, 0.75, 0.37};
	if (object -> miscellaneous_count >= 3)
	{
		sand_color.x = object -> miscellaneous[0];
		sand_color.y = object -> miscellaneous[1];
		sand_color.z = object -> miscellaneous[2];
	}
	position = (t_float_v2){ray.support.x, ray.support.z};
	if (ray.support.y < 5.0 + float_v2_noise(
			float_v2_bmul(position, 0.5), 473485546))
	{
		sand_color = float_v3_bmul(sand_color, float_v2_noise(
					float_v2_bmul(position, 10), 1231824323) * 0.125 + 0.875);
		return ((t_float_v4){sand_color.x, sand_color.y, sand_color.z, 0});
	}
	return (standard_color(object, ray));
}
