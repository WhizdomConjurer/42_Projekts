/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 09:51:35 by ghodges           #+#    #+#             */
/*   Updated: 2025/10/07 19:05:27 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef UTILS_H
# define UTILS_H
# include "../math/float_v2.h"
# include "../math/float_v3.h"
# include "../math/float_v4.h"
# include "../MLX42/include/MLX42/MLX42.h"

typedef struct s_rt_ray
{
	t_float_v3	support;
	t_float_v3	direction;
}	t_rt_ray;

float		clamp(float min, float val, float max);
void		rt_expand_ray(t_rt_ray *ray, float magnitude);

#endif