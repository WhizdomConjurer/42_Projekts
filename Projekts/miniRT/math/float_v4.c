/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   float_v4.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 16:35:32 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/04 12:04:44 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "float_v4.h"

t_float_v4	float_v4_mul(t_float_v4 vec_a, t_float_v4 vec_b)
{
	return ((t_float_v4){
		vec_a.x * vec_b.x,
		vec_a.y * vec_b.y,
		vec_a.z * vec_b.z,
		vec_a.w * vec_b.w
	});
}
