/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   objects.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 09:58:24 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/07 19:03:36 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef OBJECTS_H
# define OBJECTS_H
# define RT_EPSILON 0.001f
# include "../MLX42/include/MLX42/MLX42.h"
# include <stdbool.h>
# include <stdint.h>
# include "../math/float_v2.h"
# include "../math/float_v3.h"
# include "../math/float_m3.h"
# include "color_functions.h"
# include "normal_offset_functions.h"
# include "sky_color_functions.h"

typedef enum e_rt_object_enum
{
	RT_OBJECT_PLANE,
	RT_OBJECT_SPHERE,
	RT_OBJECT_TUBE,
	RT_OBJECT_CIRCLE,
	RT_OBJECT_POLYGON,
	RT_OBJECT_CYLINDER,
	RT_OBJECT_TRIANGLE,
	RT_OBJECT_TORUS,
	RT_OBJECT_PARABOLOID
}	t_rt_obj_enum;

typedef struct s_rt_obj
{
	int8_t						type;
	t_float_v3					color;
	t_rt_color_function			get_color;
	t_rt_normal_offset_function	get_normal_offset;
	mlx_texture_t				*color_texture;
	mlx_texture_t				*bump_texture;
	float						specular_factor;
	float						specular_exponent;
	float						mirror;
	float						*miscellaneous;
	size_t						miscellaneous_count;
	bool						culled;
	void						*equation;
}	t_rt_obj;

typedef struct s_rt_plane
{
	t_float_v3	position;
	t_float_m3	matrix;
	float		d;
}	t_rt_plane;

typedef struct s_rt_tori
{
	t_rt_ray	ray;
	float		tmin;
	float		tmax;
}	t_rt_tori;

typedef struct s_rt_sphere
{
	t_float_v3	position;
	float		radius_squared;
}	t_rt_sphere;

typedef struct s_rt_torus
{
	t_float_v3	position;
	t_float_v3	orientation;
	t_float_m3	matrix;
	float		major_radius_squared;
	float		tube_radius_squared;
}	t_rt_torus;

typedef struct s_rt_paraboloid
{
	t_float_v3	position;
	t_float_v3	orientation;
	t_float_m3	matrix;
	float		open_factor;
	float		height;
}	t_rt_paraboloid;

typedef struct s_rt_tube
{
	t_float_v3	position;
	t_float_v3	orientation;
	t_float_m3	matrix;
	float		radius_squared;
	float		height;
	bool		is_cylinder;
}	t_rt_tube;

typedef struct s_rt_circle
{
	t_rt_plane	plane;
	float		radius_squared;
}	t_rt_circle;

typedef struct s_rt_polygon
{
	t_rt_plane	plane;
	t_float_v3	tension_a;
	t_float_v3	tension_b;
	bool		is_parallelogram;
}	t_rt_polygon;

float		rt_intersect(t_rt_obj *object, t_rt_ray ray);
float		rt_intersect_plane(t_rt_plane *plane, t_rt_ray ray);
float		rt_intersect_polygon(t_rt_polygon *polygon, t_rt_ray ray);
t_float_m3	rt_get_normal_matrix(t_rt_obj *object, t_rt_ray ray);
t_float_v2	rt_get_texture_position(const t_rt_obj *object,
				t_float_v3 world_position);
t_rt_sphere	rt_create_bounding_sphere(t_rt_obj *object);

int			bracket_root(const t_rt_torus *to,
				t_rt_tori tori, float *a, float *b);
float		torus_f_local(const t_rt_torus *to, t_float_v3 p);
t_float_v3	v3_add_scaled(t_float_v3 a, t_float_v3 b, float t);
t_float_v3	torus_grad_local(const t_rt_torus *to, t_float_v3 p);
float		refine_root(const t_rt_torus *to, t_rt_tori tori,
				float a, float b);

float		rt_min_step(const t_rt_torus *to);
float		rt_eval_f(const t_rt_torus *to, t_rt_tori tori, float t);
int			rt_crossed(float f_prev, float f_cur);
float		rt_next_t(float t, float step, float tmax);
int			rt_sign_change(float a, float b);
t_float_v2	quadratic_formula(float a, float b, float c);

#endif
