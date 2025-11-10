/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   float_v3_1.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 16:38:46 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/04 17:54:41 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "float_v3.h"
#include <math.h>
#include <stdint.h>

t_float_v3	float_v3_add(t_float_v3 vec_a, t_float_v3 vec_b)
{
	return ((t_float_v3){
		vec_a.x + vec_b.x,
		vec_a.y + vec_b.y,
		vec_a.z + vec_b.z,
	});
}

t_float_v3	float_v3_sub(t_float_v3 vec_a, t_float_v3 vec_b)
{
	return ((t_float_v3){
		vec_a.x - vec_b.x,
		vec_a.y - vec_b.y,
		vec_a.z - vec_b.z
	});
}

t_float_v3	float_v3_mul(t_float_v3 vec_a, t_float_v3 vec_b)
{
	return ((t_float_v3){
		vec_a.x * vec_b.x,
		vec_a.y * vec_b.y,
		vec_a.z * vec_b.z,
	});
}

t_float_v3	float_v3_badd(t_float_v3 vector, float scalar)
{
	return ((t_float_v3){
		vector.x + scalar,
		vector.y + scalar,
		vector.z + scalar
	});
}

t_float_v3	float_v3_bmul(t_float_v3 vector, float scalar)
{
	return ((t_float_v3){
		vector.x * scalar,
		vector.y * scalar,
		vector.z * scalar
	});
}
