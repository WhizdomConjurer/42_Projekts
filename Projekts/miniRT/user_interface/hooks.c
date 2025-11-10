/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 10:35:24 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/04 12:31:07 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../render/objects.h"
#include "../MLX42/include/MLX42/MLX42.h"
#include <stdio.h>
#include "math.h"
#include "../render/utils.h"
#include "../Includes/minirt.h"
#include "../math/uint32_v2.h"
#include "../render/debug_modifier.h"

void	rt_render(t_rt_minirt *base);
void	rt_render_text(t_rt_minirt *base, char *text, t_uint32_v2 offset,
			uint32_t scale);
bool	rt_allocate_view_groups(t_rt_minirt *base, uint32_t group_grid_length);

void	on_loop(void *base_vd)
{
	t_rt_minirt *const	base = base_vd;
	t_rt_dynamic *const	dynamic_state = &base -> dynamic_state;
	double				frame_start;
	double				frame_time;

	frame_start = mlx_get_time();
	rt_render(base_vd);
	frame_time = mlx_get_time() - frame_start;
	base -> viewport.position.x
		+= (dynamic_state -> motion.x * cos(dynamic_state -> pitch)
			+ dynamic_state -> motion.z * sin(dynamic_state -> pitch))
		* frame_time * dynamic_state -> speed;
	base -> viewport.position.y += dynamic_state -> motion.y
		* frame_time * dynamic_state -> speed;
	base -> viewport.position.z
		+= (dynamic_state -> motion.z * cos(dynamic_state -> pitch)
			+ dynamic_state -> motion.x * -sin(dynamic_state -> pitch))
		* frame_time * dynamic_state -> speed;
}

static void	handle_key_press(mlx_key_data_t keydata,
		t_rt_dynamic *dynamic_state, t_rt_minirt *base)
{
	if (keydata.key == MLX_KEY_D || keydata.key == MLX_KEY_A)
		dynamic_state->motion.x = 1 - 2 * (keydata.key == MLX_KEY_A);
	if (keydata.key == MLX_KEY_SPACE || keydata.key == MLX_KEY_LEFT_SHIFT)
		dynamic_state->motion.y = 1 - 2 * (keydata.key == MLX_KEY_LEFT_SHIFT);
	if (keydata.key == MLX_KEY_W || keydata.key == MLX_KEY_S)
		dynamic_state->motion.z = 1 - 2 * (keydata.key == MLX_KEY_S);
	if (keydata.key == MLX_KEY_G)
		dynamic_state->is_mouse_grabbed = !dynamic_state->is_mouse_grabbed;
	if (keydata.key == MLX_KEY_ESCAPE)
		return (rt_clear(base), mlx_close_window(base->instance));
	if (keydata.key == MLX_KEY_RIGHT)
		rt_allocate_view_groups(base, base -> group_grid_length + 1);
	if (keydata.key == MLX_KEY_LEFT)
		rt_allocate_view_groups(base, base -> group_grid_length - 1);
	dynamic_state->speed *= 1 + (keydata.key == MLX_KEY_UP);
	dynamic_state->speed /= 1 + (keydata.key == MLX_KEY_DOWN);
	dynamic_state->enable_culling ^= (keydata.key == MLX_KEY_C);
	dynamic_state->use_msaa ^= (keydata.key == MLX_KEY_M);
	dynamic_state->debug_modifier = (dynamic_state->debug_modifier
			+ (keydata.key == MLX_KEY_R)) % RT_DEBUG_MODIFIER_MAX;
}

static void	handle_key_release(mlx_key_data_t keydata,
		t_rt_dynamic *dynamic_state)
{
	if ((keydata.key == MLX_KEY_D && dynamic_state->motion.x > 0)
		|| (keydata.key == MLX_KEY_A && dynamic_state->motion.x < 0))
		dynamic_state->motion.x = 0;
	if ((keydata.key == MLX_KEY_SPACE && dynamic_state->motion.y > 0)
		|| (keydata.key == MLX_KEY_LEFT_SHIFT && dynamic_state->motion.y < 0))
		dynamic_state->motion.y = 0;
	if ((keydata.key == MLX_KEY_W && dynamic_state->motion.z > 0)
		|| (keydata.key == MLX_KEY_S && dynamic_state->motion.z < 0))
		dynamic_state->motion.z = 0;
}

void	on_key_pressed(mlx_key_data_t keydata, void *base_vd)
{
	t_rt_dynamic *const	dynamic_state = &((t_rt_minirt *)
			base_vd)->dynamic_state;

	if (keydata.action == MLX_RELEASE)
		handle_key_release(keydata, dynamic_state);
	else if (keydata.action == MLX_PRESS)
		handle_key_press(keydata, dynamic_state, base_vd);
}

void	on_mouse_moved(double xpos, double ypos, void *base_vd)
{
	t_rt_minirt *const	base = base_vd;
	t_rt_dynamic *const	dynamic_state = &base -> dynamic_state;
	const t_float_v2	bounds = {base -> width / 2, base -> height / 2};
	t_float_v2			offset;

	if (!dynamic_state -> is_mouse_grabbed)
		return ;
	offset.x = ((float)xpos - bounds.x) / bounds.x;
	offset.y = ((float)ypos - bounds.y) / -bounds.y;
	dynamic_state -> pitch += offset.x * 0.1;
	dynamic_state -> yaw += offset.y * 0.1;
	dynamic_state -> yaw = clamp(
			M_PI * -0.5 + RT_EPSILON,
			dynamic_state -> yaw, M_PI * 0.5 - RT_EPSILON);
	base -> viewport.matrix = float_m3_orientation((t_float_v3){
			sin(dynamic_state -> pitch) * cos(dynamic_state -> yaw),
			sin(dynamic_state -> yaw),
			cos(dynamic_state -> pitch) * cos(dynamic_state -> yaw)
		});
	mlx_set_mouse_pos(base -> instance, base -> width / 2, base -> height / 2);
}
