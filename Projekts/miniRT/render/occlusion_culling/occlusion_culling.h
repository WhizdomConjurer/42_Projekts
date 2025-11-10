/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   occlusion_culling.h                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/04 20:17:16 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/04 20:19:12 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef OCCLUSION_CULLING_H
# define OCCLUSION_CULLING_H
# include "../../common.h"

void	rt_cull(t_rt_minirt *base, t_float_v3 position);
void	rt_decull(t_rt_minirt *base);

#endif