/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color_parse.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 09:23:34 by reriebsc          #+#    #+#             */
/*   Updated: 2025/10/08 19:05:20 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/minirt.h"

int	parse_color_v2(char *str, t_float_v3 *color)
{
	int		i;
	int		ret;
	char	**rgb;

	i = -1;
	ret = 0;
	rgb = ft_split(str, ',');
	while (rgb && rgb[++i])
		if (!rt_ulong(rgb[i]))
			ret = 1;
	if (array_length(rgb) != 3)
		ret = 1;
	else
	{
		color->x = (float) rt_atoic(rgb[0]) / 255;
		color->y = (float) rt_atoic(rgb[1]) / 255;
		color->z = (float) rt_atoic(rgb[2]) / 255;
	}
	rfa(rgb);
	return (ret);
}

int	rt_color_parse(char *str, t_float_v3 *color, t_float_v3 *color2)
{
	int		i;
	int		ret;
	char	**colors;

	i = -1;
	ret = 0;
	colors = ft_split(str, ';');
	if (array_length(colors) < 1)
		ret = 1;
	while (colors[++i] && colors)
	{
		if (i == 0)
			ret = parse_color_v2(colors[0], color);
		if (i == 1)
			ret = parse_color_v2(colors[1], color2);
	}
	rfa(colors);
	return (ret);
}

int	rt_colorfunktion_parse(char *str, t_rt_obj *obj)
{
	if (ft_strncmp(str, "std_c", 5) == 0)
		return (obj->get_color = standard_color, 0);
	else if (ft_strncmp(str, "ch_bo", 5) == 0)
		return (obj->get_color = checkerboard, 0);
	else if (ft_strncmp(str, "mdb", 3) == 0)
		return (obj->get_color = mandelbrot, 0);
	else if (ft_strncmp(str, "n_monc", 6) == 0)
		return (obj->get_color = noise_monochrome, 0);
	else if (ft_strncmp(str, "n_rgb", 5) == 0)
		return (obj->get_color = noise_rgb, 0);
	else if (ft_strncmp(str, "tht", 3) == 0)
		return (obj->get_color = terrain_height, 0);
	return (1);
}
