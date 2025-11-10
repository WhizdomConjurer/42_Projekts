/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks_V2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/04 12:13:41 by reriebsc          #+#    #+#             */
/*   Updated: 2025/10/04 12:17:50 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../render/objects.h"
#include "../MLX42/include/MLX42/MLX42.h"
#include <stdio.h>
#include <math.h>
#include "../render/utils.h"
#include "../Includes/minirt.h"
#include "../math/uint32_v2.h"
#include "../render/debug_modifier.h"

void	on_resize(int32_t width, int32_t height, void *base_vd)
{
	t_rt_minirt	*base;
	t_float_v3	*bare_colors;

	base = base_vd;
	bare_colors = malloc(sizeof(t_float_v3) * width * height);
	if (bare_colors == NULL)
		return ;
	if (!mlx_resize_image(base -> framebuffer, width, height))
	{
		free(bare_colors);
		return ;
	}
	free(base -> bare_colors);
	base -> bare_colors = bare_colors;
	base -> width = width;
	base -> height = height;
}
