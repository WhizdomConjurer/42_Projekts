/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_text.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 15:50:09 by ghodges           #+#    #+#             */
/*   Updated: 2025/09/27 20:08:26 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../common.h"
#include "../math/uint32_v2.h"
#include "../libft_extend/libft.h"
#include <math.h>

static void	render_font_pixel(mlx_texture_t *font_texture, uint8_t *pixel,
	char character, t_uint32_v2 position)
{
	const uint32_t	character_length = font_texture -> width / 16;

	position.y = character_length - position.y;
	position.x += ((uint32_t)character % 16) * character_length;
	position.y += ((uint32_t)character / 16) * character_length;
	position.y = font_texture -> width - position.y;
	if (!font_texture -> pixels[font_texture -> bytes_per_pixel
			* (position.x + position.y * font_texture -> width)])
		return ;
	pixel[0] = 255 - pixel[0];
	pixel[1] = 255 - pixel[1];
	pixel[2] = 255 - pixel[2];
	pixel[3] = 255;
}

static void	render_character(t_rt_minirt *base, char character,
	t_uint32_v2 offset, uint32_t scale)
{
	const uint32_t	character_length
		= (base -> font_texture -> width / 16) * scale;
	t_uint32_v2		position;
	t_uint32_v2		relative;

	position = offset;
	position.y += ((character_length * 3) / 8)
		* (character == 'g' || character == 'p'
			|| character == 'q' || character == 'y');
	relative = (t_uint32_v2){0, 0};
	while (relative.y < character_length)
	{
		render_font_pixel(base -> font_texture, base -> framebuffer -> pixels
			+ 4 * (position.x + position.y * base -> framebuffer -> width),
			character, (t_uint32_v2){relative.x / scale, relative.y / scale});
		position.x++;
		if (++relative.x < character_length)
			continue ;
		position.x = offset.x;
		position.y++;
		relative.x = 0;
		relative.y++;
	}
}

void	rt_render_text(
	t_rt_minirt *base, char *text, t_uint32_v2 offset, uint32_t scale)
{
	uint32_t	character_length;
	t_uint32_v2	position;

	if (base -> font_texture == NULL)
		return ;
	character_length = (base -> font_texture -> width / 16) * scale;
	position = offset;
	while (*text != '\0'
		&& position.y < base -> framebuffer -> height - character_length)
	{
		if (!ft_isspace(*text))
			render_character(base, *text, position, scale);
		position.x += character_length;
		if (*(text++) == '\n' || position.x >= base -> framebuffer -> width)
		{
			position.x = offset.x;
			position.y += character_length + (character_length / 2);
		}
	}
}
