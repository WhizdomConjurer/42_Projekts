/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   float_v3.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 15:39:16 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/08 13:04:04 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FLOAT_V3_H
# define FLOAT_V3_H
# include <stdint.h>

typedef struct s_float_v3
{
	float	x;
	float	y;
	float	z;
}	t_float_v3;

t_float_v3	float_v3_add(t_float_v3 vec_a, t_float_v3 vec_b);
t_float_v3	float_v3_sub(t_float_v3 vec_a, t_float_v3 vec_b);
t_float_v3	float_v3_mul(t_float_v3 vec_a, t_float_v3 vec_b);
t_float_v3	float_v3_badd(t_float_v3 vector, float scalar);
t_float_v3	float_v3_bmul(t_float_v3 vector, float scalar);
t_float_v3	float_v3_bdiv(t_float_v3 vector, float scalar);
float		float_v3_scalar(t_float_v3 vec_a, t_float_v3 vec_b);
float		float_v3_length(t_float_v3 vector);
t_float_v3	float_v3_normalize(t_float_v3 vector);
t_float_v3	float_v3_cross(t_float_v3 vec_a, t_float_v3 vec_b);
t_float_v3	float_v3_hash(t_float_v3 position, uint32_t seed);
float		float_v3_noise(t_float_v3 position, uint32_t seed);

#endif