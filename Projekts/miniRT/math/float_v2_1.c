/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   float_v2_1.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 10:29:34 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/04 18:00:14 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "float_v2.h"

t_float_v2	float_v2_add(t_float_v2 vec_a, t_float_v2 vec_b)
{
	return ((t_float_v2){
		vec_a.x + vec_b.x,
		vec_a.y + vec_b.y
	});
}

t_float_v2	float_v2_sub(t_float_v2 vec_a, t_float_v2 vec_b)
{
	return ((t_float_v2){
		vec_a.x - vec_b.x,
		vec_a.y - vec_b.y
	});
}

t_float_v2	float_v2_badd(t_float_v2 vector, float scalar)
{
	return ((t_float_v2){
		vector.x + scalar,
		vector.y + scalar
	});
}
