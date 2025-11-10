/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   light.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 20:29:39 by reriebsc          #+#    #+#             */
/*   Updated: 2025/10/06 18:02:40 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/minirt.h"

t_rt_light	*rt_light_create(t_rt_minirt *miniRT)
{
	size_t		old_size;
	size_t		new_size;
	t_rt_light	*light;

	old_size = miniRT->light_count * sizeof(t_rt_light);
	new_size = (miniRT->light_count + 1) * sizeof(t_rt_light);
	miniRT->lights = ft_realloc(miniRT->lights, old_size, new_size);
	if (!miniRT->lights)
		return (NULL);
	light = &miniRT->lights[miniRT->light_count];
	miniRT->light_count++;
	ft_memset(light, 0, sizeof(*light));
	if (!light)
		return (0);
	return (light);
}
