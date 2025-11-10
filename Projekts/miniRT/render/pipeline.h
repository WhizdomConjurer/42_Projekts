/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipeline.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 19:22:06 by ghodges           #+#    #+#             */
/*   Updated: 2025/09/28 15:08:19 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPELINE_H
# define PIPELINE_H
# define RT_PIPELINE_STAGE_RENDER 0
# define RT_PIPELINE_STAGE_RESAMPLE 1
# include "../common.h"

void	rt_execute_pipeline_stage(
			t_rt_minirt *base, t_float_v2 view_increment, int8_t stage);

#endif