/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   float_m3.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 12:36:14 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/04 11:59:32 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FLOAT_M3_H
# define FLOAT_M3_H
# include"float_v3.h"

typedef struct s_float_m3
{
	t_float_v3	x;
	t_float_v3	y;
	t_float_v3	z;
}	t_float_m3;

t_float_v3	float_m3_transform(t_float_m3 matrix, t_float_v3 vector);
t_float_m3	float_m3_mul(t_float_m3 mat_a, t_float_m3 mat_b);
t_float_m3	float_m3_orientation(t_float_v3 axis_z);
t_float_m3	float_m3_orientation_abnormal(t_float_v3 axis_z);
t_float_m3	float_m3_transpose(t_float_m3 matrix);

#endif