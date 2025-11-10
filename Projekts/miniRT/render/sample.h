/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sample.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 13:22:29 by ghodges           #+#    #+#             */
/*   Updated: 2025/09/17 19:11:19 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SAMPLE_H
# define SAMPLE_H
# include <stdint.h>
# include "../MLX42/include/MLX42/MLX42.h"
# include "../math/float_v2.h"
# include "../math/float_v3.h"
# include "../math/float_v4.h"

t_float_v4	rt_sample_color(mlx_texture_t *texture, t_float_v2 position);
t_float_v3	rt_sample_normal(mlx_texture_t *texture, t_float_v2 position);

#endif