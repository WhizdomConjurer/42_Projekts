/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   common.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/18 11:38:09 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/08 15:29:32 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef COMMON_H
# define COMMON_H
# include "grouping/light_groups.h"
# include "render/objects.h"

typedef struct s_rt_ambient
{
	float		ratio;
	t_float_v3	color;
}	t_rt_ambient;

typedef struct s_rt_viewport // Camera
{
	t_float_v3	position;
	t_float_m3	matrix;
	float		fov;
	t_rt_plane	frustum[5];
}	t_rt_viewport;

typedef struct s_rt_light
{
	t_float_v3	position;
	t_float_v3	color;
	float		brightness;
	bool		culled;
	t_rt_obj	**groups[RT_LIGHT_GROUP_COUNT];
}	t_rt_light;

typedef struct s_rt_dynamic
{
	float		pitch;
	float		yaw;
	t_float_v3	motion;
	bool		is_mouse_grabbed;
	float		speed;
	bool		enable_culling;
	bool		use_msaa;
	uint8_t		debug_modifier;
}	t_rt_dynamic;

typedef struct s_rt_minirt
{
	char			*path;
	mlx_texture_t	**textures;
	mlx_texture_t	**normal_maps;
	size_t			texture_count;
	size_t			normal_count;
	char			**texture_paths;
	char			**normal_map_paths;
	size_t			texture_cap;
	size_t			normal_cap;
	uint32_t		width;
	uint32_t		height;
	float			aspectratio;
	mlx_t			*instance;
	mlx_image_t		*framebuffer;
	mlx_texture_t	*font_texture;
	t_float_v3		*bare_colors;
	t_float_v2		view_bound;
	t_rt_viewport	viewport;
	t_rt_ambient	ambient;
	t_rt_sky_color	get_sky_color;
	t_rt_obj		*objects;
	t_rt_light		*lights;
	t_rt_obj		**view_groups;
	size_t			obj_count;
	size_t			light_count;
	uint32_t		group_grid_length;
	t_rt_dynamic	dynamic_state;
	size_t			thread_count;
	void			*thread_context;
	char			*err;
	int				l_nbr;
	char			*line;
}	t_rt_minirt;

#endif