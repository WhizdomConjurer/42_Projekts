/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug_text.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 18:40:07 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/04 19:58:23 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../common.h"
#include "../math/uint32_v2.h"
#include "../libft_extend/libft.h"
#include <math.h>

void	rt_render_text(
			t_rt_minirt *base, char *text, t_uint32_v2 offset, uint32_t scale);

static char	*append_float(float value, char *string)
{
	unsigned int	integral;
	char			*backwards_string;

	if (value < 0)
		*(string++) = '-';
	value = fabs(value);
	integral = value;
	while (integral > 0 && ++string)
		integral /= 10;
	integral = value;
	backwards_string = string;
	if (integral == 0)
		*(string++) = '0';
	while (integral > 0)
	{
		*(--backwards_string) = (char)(integral % 10 + '0');
		integral /= 10;
	}
	if (fmod(value, 1.f) < RT_EPSILON)
		return (string);
	*(string++) = '.';
	while (integral++ < 6)
		*(string++) = (char)((int)(value * pow(10, integral)) % 10 + '0');
	return (string);
}

static char	*append_location_and_scene_data(t_rt_minirt *base, char *string)
{
	string += ft_strlcpy(string, "\n", 10000);
	string = append_float(base -> obj_count, string);
	string += ft_strlcpy(string, " objects; ", 10000);
	string = append_float(base -> light_count, string);
	string += ft_strlcpy(string, " lights\n", 10000);
	string += ft_strlcpy(string, "resolution: ", 10000);
	string = append_float(base -> framebuffer -> width, string);
	string += ft_strlcpy(string, " x ", 10000);
	string = append_float(base -> framebuffer -> height, string);
	string += ft_strlcpy(string, "\nx:", 10000);
	string = append_float(base -> viewport.position.x, string);
	string += ft_strlcpy(string, ", y:", 10000);
	string = append_float(base -> viewport.position.y, string);
	string += ft_strlcpy(string, ", z:", 10000);
	string = append_float(base -> viewport.position.z, string);
	string += ft_strlcpy(string, "\npitch:", 10000);
	string = append_float(
			abs((int)((base -> dynamic_state.pitch / M_PI) * 180) % 180),
			string);
	string += ft_strlcpy(string, ", yaw:", 10000);
	string = append_float(
			(int)((base -> dynamic_state.yaw / M_PI) * 180), string);
	string += ft_strlcpy(string, ", fov:", 10000);
	string = append_float((int)base -> viewport.fov, string);
	return (string);
}

static char	*append_optimizations(t_rt_minirt *base, char *string)
{
	string += ft_strlcpy(string, "\n\nview groups: ", 10000);
	string = append_float(
			base -> group_grid_length * base -> group_grid_length, string);
	string += ft_strlcpy(string, "\nlight groups: ", 10000);
	string = append_float(RT_LIGHT_GROUP_COUNT, string);
	if (base -> dynamic_state.enable_culling)
		string += ft_strlcpy(string, "\nculling: enabled", 10000);
	else
		string += ft_strlcpy(string, "\nculling: disabled", 10000);
	if (base -> dynamic_state.use_msaa)
		string += ft_strlcpy(string, "\nMSAA: enabled", 10000);
	else
		string += ft_strlcpy(string, "\nMSAA: disabled", 10000);
	string += ft_strlcpy(string, "\n\nthreads: ", 10000);
	if (base -> thread_count == 0)
		string += ft_strlcpy(string, "1 [main thread]", 10000);
	else
		string = append_float(base -> thread_count, string);
	return (string);
}

void	rt_render_debug_text(t_rt_minirt *base)
{
	static float	frame_start;
	float			frame_end;
	float			frame_time;
	char			debug_text[10000];
	char			*string;

	frame_end = mlx_get_time();
	frame_time = frame_end - frame_start;
	frame_start = frame_end;
	ft_bzero(debug_text, 10000);
	string = append_float((int)(frame_time * 1000), debug_text);
	string += ft_strlcpy(string, " ms", 10000);
	if (frame_time <= 1.f)
	{
		string += ft_strlcpy(string, "; ", 10000);
		string = append_float((int)(1 / frame_time), string);
		string += ft_strlcpy(string, " fps", 10000);
	}
	string = append_location_and_scene_data(base, string);
	string = append_optimizations(base, string);
	rt_render_text(base, debug_text, (t_uint32_v2){5, 5}, 1);
	if (!base -> dynamic_state.is_mouse_grabbed)
		rt_render_text(base, "[Mouse not bound]", (t_uint32_v2)
		{5, base -> framebuffer -> height - 40}, 2);
}
