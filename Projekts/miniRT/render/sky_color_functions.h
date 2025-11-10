/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sky_color_functions.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 11:04:53 by ghodges           #+#    #+#             */
/*   Updated: 2025/09/30 13:59:20 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SKY_COLOR_FUNCTIONS_H
# define SKY_COLOR_FUNCTIONS_H
# include "../math/float_v3.h"

typedef t_float_v3	(*t_rt_sky_color)(t_float_v3 direction);

t_float_v3	standard_sky_color(t_float_v3 direction);
t_float_v3	direction_as_color(t_float_v3 direction);
t_float_v3	earth_day(t_float_v3 direction);
t_float_v3	earth_night(t_float_v3 direction);

#endif