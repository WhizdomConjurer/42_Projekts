/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   objects.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 11:13:51 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/08 19:09:32 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "objects.h"
#include <float.h>
#include <math.h>

float		rt_intersect_plane(t_rt_plane *plane, t_rt_ray ray);
float		rt_intersect_sphere(t_rt_sphere *sphere, t_rt_ray ray);
float		rt_intersect_tube(t_rt_tube *tube, t_rt_ray ray);
float		rt_intersect_circle(t_rt_circle *circle, t_rt_ray ray);
float		rt_intersect_polygon(t_rt_polygon *polygon, t_rt_ray ray);
float		rt_intersect_torus(t_rt_torus *to, t_rt_ray ray);
float		rt_intersect_paraboloid(t_rt_paraboloid *pa, t_rt_ray ray);

float	rt_intersect(t_rt_obj *object, t_rt_ray ray)
{
	if (object->type == RT_OBJECT_PLANE)
		return (rt_intersect_plane(object->equation, ray));
	else if (object->type == RT_OBJECT_SPHERE)
		return (rt_intersect_sphere(object->equation, ray));
	else if (object->type == RT_OBJECT_TUBE)
		return (rt_intersect_tube(object->equation, ray));
	else if (object->type == RT_OBJECT_CIRCLE)
		return (rt_intersect_circle(object->equation, ray));
	else if (object->type == RT_OBJECT_POLYGON)
		return (rt_intersect_polygon(object->equation, ray));
	else if (object->type == RT_OBJECT_TORUS)
		return (rt_intersect_torus(object->equation, ray));
	else if (object->type == RT_OBJECT_PARABOLOID)
		return (rt_intersect_paraboloid(object->equation, ray));
	return (-1);
}

t_float_v3	rt_get_torus_normal(t_rt_torus *torus, t_float_v3 position);
t_float_v3	rt_get_paraboloid_normal(
				t_rt_paraboloid *paraboloid, t_float_v3 position);

t_float_m3	rt_get_normal_matrix(t_rt_obj *object, t_rt_ray ray)
{
	t_float_v3		normal;
	t_float_m3		matrix;
	const t_rt_tube	*tube = object -> equation;

	if (object -> type == RT_OBJECT_SPHERE)
		normal = float_v3_sub(ray.support,
				((t_rt_sphere *)object -> equation)-> position);
	else if (object -> type == RT_OBJECT_TUBE)
		normal = float_v3_cross(float_v3_cross(tube -> orientation,
					float_v3_sub(ray.support, tube -> position)),
				tube -> orientation);
	else if (object -> type == RT_OBJECT_TORUS)
		normal = rt_get_torus_normal(object -> equation, ray.support);
	else if (object -> type == RT_OBJECT_PARABOLOID)
		normal = rt_get_paraboloid_normal(object -> equation, ray.support);
	if (object -> type == RT_OBJECT_PLANE || object -> type == RT_OBJECT_CIRCLE
		|| object -> type == RT_OBJECT_POLYGON)
		matrix = ((t_rt_plane *)object -> equation)-> matrix;
	else
		matrix = float_m3_orientation_abnormal(normal);
	if (float_v3_scalar(ray.direction, matrix.z) >= 0)
		matrix.z = float_v3_bmul(matrix.z, -1);
	return (matrix);
}

t_float_v2	rt_plane_texture_position(
				t_rt_plane *plane, t_float_v3 world_position);
t_float_v2	rt_sphere_texture_position(
				t_rt_sphere *sphere, t_float_v3 world_position);
t_float_v2	rt_tube_texture_position(
				t_rt_tube *tube, t_float_v3 world_position);
t_float_v2	rt_torus_texture_position(
				t_rt_torus *torus, t_float_v3 world_position);

t_float_v2	rt_get_texture_position(
	const t_rt_obj *object, t_float_v3 world_position)
{
	if (object->type == RT_OBJECT_PLANE
		|| object->type == RT_OBJECT_CIRCLE
		|| object -> type == RT_OBJECT_POLYGON)
		return (rt_plane_texture_position(object->equation, world_position));
	else if (object->type == RT_OBJECT_SPHERE)
		return (rt_sphere_texture_position(object->equation, world_position));
	else if (object->type == RT_OBJECT_TUBE)
		return (rt_tube_texture_position(object->equation, world_position));
	else if (object->type == RT_OBJECT_TORUS)
		return (rt_torus_texture_position(object->equation, world_position));
	return ((t_float_v2){0, 0});
}

t_rt_sphere	rt_create_bounding_sphere_paraboloid(t_rt_paraboloid *paraboloid);
t_rt_sphere	rt_create_bounding_sphere_polygon(t_rt_polygon *polygon);

t_rt_sphere	rt_create_bounding_sphere(t_rt_obj *object)
{
	t_rt_tube	*tube;
	t_rt_circle	*circle;
	t_rt_torus	*torus;

	if (object -> type == RT_OBJECT_SPHERE)
		return (*(t_rt_sphere *)object->equation);
	if (object -> type == RT_OBJECT_TUBE)
		return (tube = object -> equation, (t_rt_sphere){
			float_v3_add(tube -> position,
				float_v3_bmul(tube -> orientation, tube -> height * 0.5)),
			tube -> radius_squared + pow(tube -> height * 0.5, 2)});
	if (object -> type == RT_OBJECT_CIRCLE)
		return (circle = object -> equation,
			(t_rt_sphere){circle -> plane.position, circle -> radius_squared});
	if (object -> type == RT_OBJECT_TORUS)
		return (torus = object -> equation, (t_rt_sphere){torus -> position,
			torus -> major_radius_squared + torus -> tube_radius_squared + 2
			* sqrt(torus->major_radius_squared * torus->tube_radius_squared)});
	if (object -> type == RT_OBJECT_PARABOLOID)
		return (rt_create_bounding_sphere_paraboloid(object -> equation));
	if (object -> type == RT_OBJECT_POLYGON)
		return (rt_create_bounding_sphere_polygon(object -> equation));
	return ((t_rt_sphere){(t_float_v3){0, 0, 0}, FLT_MAX});
}
