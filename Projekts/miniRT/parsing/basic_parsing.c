/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   basic_parsing.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 19:50:55 by reriebsc          #+#    #+#             */
/*   Updated: 2025/10/07 18:47:12 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/minirt.h"

int	rt_light_parse(t_rt_minirt *miniRT, char *line)
{
	t_rt_light	*light;
	int			i;
	char		**par;

	par = ft_split(line, ' ');
	if (array_length(par) != 4)
		return (rfa(par), rt_error_parsing(ERR_INV_NP_PAR, miniRT, line));
	light = rt_light_create(miniRT);
	i = 0;
	while (par && par[++i])
	{
		if (i == 1 && rt_vectore_parse(par[i], &light->position))
			return (rfa(par), rt_error_parsing(ERR_INV_NB_CORD, miniRT, line));
		if (i == 2 && rt_float_parse(par[i], &light->brightness))
			return (rfa(par), rt_error_parsing(ERR_NOT_A_FLOAT, miniRT, line));
		if (i == 3 && parse_color_v2(par[i], &light->color))
			return (rfa(par), rt_error_parsing(ERR_INV_NB_COLORS,
					miniRT, line));
	}
	rfa(par);
	return (0);
}

int	rt_ambient_parse(t_rt_minirt *miniRT, char *line)
{
	int				i;
	char			**par;
	t_rt_ambient	ambient;

	if (miniRT->ambient.ratio != -1)
		return (rt_error_parsing(ERR_INV_AB_PAR, miniRT, line));
	par = ft_split(line, ' ');
	if (array_length(par) != 3)
		return (rfa(par), rt_error_parsing(ERR_INV_NP_PAR, miniRT, line));
	ft_bzero(&ambient, sizeof(t_rt_ambient));
	i = 0;
	while (par && par[++i])
	{
		if (i == 1 && rt_float_parse(par[i], &ambient.ratio))
			return (rfa(par), rt_error_parsing(ERR_NOT_A_FLOAT, miniRT, line));
		if (i == 2 && parse_color_v2(par[i], &ambient.color))
			return (rfa(par), rt_error_parsing(ERR_INV_NB_COLORS,
					miniRT, line));
	}
	miniRT->ambient = ambient;
	rfa(par);
	return (0);
}

int	rt_cam_parse(t_rt_minirt *miniRT, char *line, int i)
{
	t_rt_viewport	camera;
	t_float_v3		orientation;
	char **const	par = ft_split(line, ' ');

	if (miniRT->viewport.fov != -1)
		return (rfa(par), rt_error_parsing(ERR_INV_CAM_PAR, miniRT, line));
	if (array_length(par) != 4)
		return (rfa(par), rt_error_parsing(ERR_INV_NP_PAR, miniRT, line));
	ft_bzero(&camera, sizeof(t_rt_viewport));
	while (par && par[++i])
	{
		if (i == 1 && rt_vectore_parse(par[i], &camera.position))
			return (rfa(par), rt_error_parsing(ERR_INV_NB_CORD, miniRT, line));
		if (i == 2 && rt_vectore_parse(par[i], &orientation))
			return (rfa(par), rt_error_parsing(ERR_INV_NB_ORIENT,
					miniRT, line));
		if (i == 3 && rt_ulong_parse(par[i], &camera.fov))
			return (rfa(par), rt_error_parsing(ERR_NOT_A_ULONG, miniRT, line));
	}
	miniRT->viewport = camera;
	miniRT->viewport.matrix = float_m3_orientation(orientation);
	miniRT->dynamic_state.pitch = atan2(orientation.x, orientation.z);
	miniRT->dynamic_state.yaw = atan2(orientation.y, sqrt(orientation.x
				* orientation.x + orientation.z * orientation.z));
	return (rfa(par), 0);
}
