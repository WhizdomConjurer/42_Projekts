/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   float_v2.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 10:30:53 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/08 13:03:54 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FLOAT_V2_H
# define FLOAT_V2_H
# include <stdint.h>

typedef struct s_float_v2
{
	float	x;
	float	y;
}	t_float_v2;

t_float_v2	float_v2_add(t_float_v2 vec_a, t_float_v2 vec_b);
t_float_v2	float_v2_sub(t_float_v2 vec_a, t_float_v2 vec_b);
t_float_v2	float_v2_badd(t_float_v2 vector, float scalar);
t_float_v2	float_v2_bmul(t_float_v2 vector, float scalar);
t_float_v2	float_v2_bdiv(t_float_v2 vector, float scalar);
float		float_v2_scalar(t_float_v2 vec_a, t_float_v2 vec_b);
t_float_v2	float_v2_hash(t_float_v2 position, uint32_t seed);
float		float_v2_noise(t_float_v2 position, uint32_t seed);

#endif