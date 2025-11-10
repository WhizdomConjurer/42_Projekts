/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   normal_offset_functions.h                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 11:43:33 by ghodges           #+#    #+#             */
/*   Updated: 2025/09/28 18:20:34 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef NORMAL_OFFSET_FUNCTIONS_H
# define NORMAL_OFFSET_FUNCTIONS_H
# include "../math/float_v3.h"
# include <stdint.h>

typedef struct s_rt_obj	t_rt_obj;

typedef t_float_v3		(*t_rt_normal_offset_function)(
	const t_rt_obj *object, t_float_v3 world_position);

t_float_v3	standard_normal(const t_rt_obj *object, t_float_v3 world_position);
t_float_v3	water_normal(const t_rt_obj *object, t_float_v3 world_position);

#endif