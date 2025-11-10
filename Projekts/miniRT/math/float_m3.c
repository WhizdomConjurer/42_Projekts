/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   float_m3.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 11:00:08 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/04 18:02:39 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include"float_m3.h"

t_float_v3	float_m3_transform(t_float_m3 matrix, t_float_v3 vector)
{
	return ((t_float_v3){
		matrix.x.x * vector.x + matrix.y.x * vector.y + matrix.z.x * vector.z,
		matrix.x.y * vector.x + matrix.y.y * vector.y + matrix.z.y * vector.z,
		matrix.x.z * vector.x + matrix.y.z * vector.y + matrix.z.z * vector.z
	});
}

t_float_m3	float_m3_mul(t_float_m3 mat_a, t_float_m3 mat_b)
{
	return ((t_float_m3){{
			mat_a.x.x * mat_b.x.x + mat_a.y.x
			* mat_b.x.y + mat_a.z.x * mat_b.x.z,
			mat_a.x.x * mat_b.y.x + mat_a.y.x
			* mat_b.y.y + mat_a.z.x * mat_b.y.z,
			mat_a.x.x * mat_b.z.x + mat_a.y.x
			* mat_b.z.y + mat_a.z.x * mat_b.z.z
		}, {
			mat_a.x.y * mat_b.z.x + mat_a.y.y
			* mat_b.z.y + mat_a.z.y * mat_b.z.z,
			mat_a.x.y * mat_b.x.x + mat_a.y.y
			* mat_b.x.y + mat_a.z.y * mat_b.x.z,
			mat_a.x.y * mat_b.y.x + mat_a.y.y
			* mat_b.y.y + mat_a.z.y * mat_b.y.z
		}, {
			mat_a.x.z * mat_b.x.x + mat_a.y.z
			* mat_b.x.y + mat_a.z.z * mat_b.x.z,
			mat_a.x.z * mat_b.y.x + mat_a.y.z
			* mat_b.y.y + mat_a.z.z * mat_b.y.z,
			mat_a.x.z * mat_b.z.x + mat_a.y.z
			* mat_b.z.y + mat_a.z.z * mat_b.z.z
		}});
}

t_float_m3	float_m3_orientation(t_float_v3 axis_z)
{
	t_float_m3	matrix;
	t_float_v3	reference_axis;

	matrix.z = float_v3_normalize(axis_z);
	if (matrix.z.x == 0 && matrix.z.z == 0)
		reference_axis = (t_float_v3){0, 0, -1};
	else
		reference_axis = (t_float_v3){0, 1, 0};
	matrix.x = float_v3_normalize(float_v3_cross(reference_axis, matrix.z));
	matrix.y = float_v3_normalize(float_v3_cross(matrix.z, matrix.x));
	return (matrix);
}

t_float_m3	float_m3_orientation_abnormal(t_float_v3 axis_z)
{
	t_float_m3	matrix;
	t_float_v3	reference_axis;

	matrix.z = axis_z;
	if (matrix.z.x == 0 && matrix.z.z == 0)
		reference_axis = (t_float_v3){0, 0, -1};
	else
		reference_axis = (t_float_v3){0, 1, 0};
	matrix.x = float_v3_cross(reference_axis, matrix.z);
	matrix.y = float_v3_cross(matrix.z, matrix.x);
	return (matrix);
}

t_float_m3	float_m3_transpose(t_float_m3 matrix)
{
	return ((t_float_m3){
		(t_float_v3){matrix.x.x, matrix.y.x, matrix.z.x},
		(t_float_v3){matrix.x.y, matrix.y.y, matrix.z.y},
		(t_float_v3){matrix.x.z, matrix.y.z, matrix.z.z}
	});
}
