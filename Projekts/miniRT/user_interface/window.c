/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 21:52:08 by reriebsc          #+#    #+#             */
/*   Updated: 2025/10/07 18:43:47 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/minirt.h"

void	on_loop(void *base_vd);
void	on_key_pressed(mlx_key_data_t keydata, void *base_vd);
void	on_mouse_moved(double xpos, double ypos, void *base_vd);
void	on_scroll(double xdelta, double ydelta, void *base_vd);
void	on_click(
			mouse_key_t key, action_t action, modifier_key_t mods,
			void *base_vd);
void	on_resize(int32_t width, int32_t height, void *base_vd);
bool	rt_allocate_view_groups(t_rt_minirt *base, uint32_t group_grid_length);

void	init_values(t_rt_minirt *miniRT)
{
	miniRT->height = WIN_HEIGHT;
	miniRT->width = WIN_WIDTH;
	miniRT->dynamic_state.speed = 1;
	miniRT->dynamic_state.enable_culling = true;
	miniRT->dynamic_state.use_msaa = true;
	mlx_loop_hook(miniRT->instance, on_loop, miniRT);
	mlx_key_hook(miniRT->instance, on_key_pressed, miniRT);
	mlx_cursor_hook(miniRT->instance, on_mouse_moved, miniRT);
	mlx_scroll_hook(miniRT->instance, on_scroll, miniRT);
	mlx_mouse_hook(miniRT->instance, on_click, miniRT);
	mlx_resize_hook(miniRT->instance, on_resize, miniRT);
}

bool	rt_init(t_rt_minirt *miniRT)
{
	if (!miniRT->get_sky_color)
		miniRT->get_sky_color = standard_sky_color;
	if (!rt_generate_light_groups(miniRT))
		return (false);
	miniRT->instance = mlx_init(WIN_WIDTH, WIN_HEIGHT,
			"Mini Ray Tracer", true);
	if (miniRT -> instance == NULL)
		return (false);
	init_values(miniRT);
	miniRT->framebuffer = mlx_new_image(miniRT->instance,
			miniRT -> width, miniRT -> height);
	if (miniRT -> framebuffer == NULL)
		return (false);
	miniRT->font_texture = mlx_load_png("textures/font.png");
	if (miniRT -> font_texture == NULL)
		return (false);
	miniRT->bare_colors = malloc(sizeof(t_float_v3)
			* miniRT->framebuffer->width * miniRT->framebuffer->height);
	if (miniRT -> bare_colors == NULL)
		return (false);
	if (!rt_allocate_view_groups(miniRT, 16))
		return (false);
	mlx_image_to_window(miniRT->instance, miniRT->framebuffer, 0, 0);
	return (true);
}
