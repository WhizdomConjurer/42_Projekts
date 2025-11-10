/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   grouping.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 18:06:30 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/04 12:23:20 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GROUPING_H
# define GROUPING_H
# include "../common.h"

bool		rt_is_sphere_in_group(t_rt_sphere sphere, t_rt_plane *planes);
bool		rt_is_polygon_in_group(t_rt_polygon *polygon, t_rt_plane *planes);
bool		rt_is_plane_in_view_group(
				t_rt_plane *plane, t_rt_viewport *viewport,
				t_float_v3 *directions);
t_rt_plane	rt_generate_sparse_plane(
				t_float_v3 position, t_float_v3 left, t_float_v3 right);

#endif