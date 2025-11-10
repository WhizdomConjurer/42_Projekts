/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sample.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 13:02:42 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/06 15:32:27 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <math.h>
#include "sample.h"
#include "../math/uint32_v2.h"

static uint32_t	get_sample_index(mlx_texture_t *texture, t_float_v2 position)
{
	double		integral;
	t_uint32_v2	sample_pos;
	uint32_t	index;

	position.x = modf(position.x, &integral) + (position.x < 0);
	position.y = modf(position.y, &integral) + (position.y < 0);
	sample_pos.x = (uint32_t)(position.x * (float)texture -> width);
	sample_pos.y = (uint32_t)((1 - position.y) * (float)texture -> height);
	sample_pos.x -= (sample_pos.x == texture -> width);
	sample_pos.y -= (sample_pos.y == texture -> height);
	index = (sample_pos.x + sample_pos.y * texture -> width)
		* texture -> bytes_per_pixel;
	return (index);
}

t_float_v4	rt_sample_color(mlx_texture_t *texture, t_float_v2 position)
{
	uint8_t		*pixel_pt;
	t_float_v4	color;

	pixel_pt = texture -> pixels
		+ get_sample_index(texture, position);
	color = (t_float_v4){0, 0, 0, 0};
	if (texture -> bytes_per_pixel < 1)
		return (color);
	color.x = ((float)*(pixel_pt++)) / 255;
	if (texture -> bytes_per_pixel < 2)
		return (color);
	color.y = ((float)*(pixel_pt++)) / 255;
	if (texture -> bytes_per_pixel < 3)
		return (color);
	color.z = ((float)*(pixel_pt++)) / 255;
	if (texture -> bytes_per_pixel < 4)
		return (color);
	color.w = ((float)*(pixel_pt++)) / 255;
	return (color);
}

t_float_v3	rt_sample_normal(mlx_texture_t *texture, t_float_v2 position)
{
	uint8_t		*pixel_pt;
	t_float_v3	normal;

	pixel_pt = texture -> pixels + get_sample_index(texture, position);
	normal = (t_float_v3){0, 0, 0};
	if (texture -> bytes_per_pixel < 1)
		return (normal);
	normal.x = ((float)*(pixel_pt++)) / 127.5 - 1;
	if (texture -> bytes_per_pixel < 2)
		return (normal);
	normal.y = ((float)*(pixel_pt++)) / 127.5 - 1;
	if (texture -> bytes_per_pixel < 3)
		return (normal);
	normal.z = ((float)*(pixel_pt++)) / 127.5 - 1;
	return (normal);
}
