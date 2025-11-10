/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   float_v2_2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/04 17:55:57 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/04 17:56:13 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "float_v2.h"

t_float_v2	float_v2_bmul(t_float_v2 vector, float scalar)
{
	return ((t_float_v2){
		vector.x * scalar,
		vector.y * scalar
	});
}

t_float_v2	float_v2_bdiv(t_float_v2 vector, float scalar)
{
	return ((t_float_v2){
		vector.x / scalar,
		vector.y / scalar
	});
}

float	float_v2_scalar(t_float_v2 vec_a, t_float_v2 vec_b)
{
	return (vec_a.x * vec_b.x + vec_a.y * vec_b.y);
}
