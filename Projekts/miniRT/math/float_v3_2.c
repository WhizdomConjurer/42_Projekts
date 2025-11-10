/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   float_v3_2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/04 17:54:36 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/04 18:01:10 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <math.h>
#include "float_v3.h"

t_float_v3	float_v3_bdiv(t_float_v3 vector, float scalar)
{
	return ((t_float_v3){
		vector.x / scalar,
		vector.y / scalar,
		vector.z / scalar
	});
}

float	float_v3_scalar(t_float_v3 vec_a, t_float_v3 vec_b)
{
	return (vec_a.x * vec_b.x + vec_a.y * vec_b.y + vec_a.z * vec_b.z);
}

float	float_v3_length(t_float_v3 vector)
{
	return (sqrt(float_v3_scalar(vector, vector)));
}

t_float_v3	float_v3_normalize(t_float_v3 vector)
{
	const float	hypotenuse = float_v3_length(vector);

	return ((t_float_v3){
		vector.x / hypotenuse,
		vector.y / hypotenuse,
		vector.z / hypotenuse
	});
}

t_float_v3	float_v3_cross(t_float_v3 vec_a, t_float_v3 vec_b)
{
	return ((t_float_v3){
		vec_a.y * vec_b.z - vec_a.z * vec_b.y,
		vec_a.z * vec_b.x - vec_a.x * vec_b.z,
		vec_a.x * vec_b.y - vec_a.y * vec_b.x
	});
}
