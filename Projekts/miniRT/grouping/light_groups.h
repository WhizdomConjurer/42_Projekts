/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   light_groups.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 13:10:15 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/06 16:28:03 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIGHT_GROUPS_H
# define LIGHT_GROUPS_H
# define RT_LIGHT_GROUP_GRID_LENGTH 16
# define RT_LIGHT_GROUP_GRID_SIZE 256
# define RT_LIGHT_GROUP_COUNT 1536
# define RT_LIGHT_GROUP_INCREMENT 0.125f
# include <stdbool.h>

typedef struct s_rt_minirt	t_rt_minirt;

void	rt_free_light_groups(t_rt_minirt *base);
bool	rt_generate_light_groups(t_rt_minirt *base);

#endif