/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   float_v4.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 09:47:00 by ghodges           #+#    #+#             */
/*   Updated: 2025/09/09 16:37:04 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FLOAT_V4_H
# define FLOAT_V4_H

typedef struct s_float_v4
{
	float	x;
	float	y;
	float	z;
	float	w;
}	t_float_v4;

t_float_v4	float_v4_mul(t_float_v4 vec_a, t_float_v4 vec_b);

#endif