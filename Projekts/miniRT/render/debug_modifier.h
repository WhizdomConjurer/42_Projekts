/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug_modifier.h                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/28 18:48:09 by ghodges           #+#    #+#             */
/*   Updated: 2025/09/29 16:34:45 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DEBUG_MODIFIER_H
# define DEBUG_MODIFIER_H

typedef enum e_debug_modifier
{
	RT_DEBUG_MODIFIER_NONE,
	RT_DEBUG_MODIFIER_RENDER_NORMALS,
	RT_DEBUG_MODIFIER_MAX
}	t_debug_modifier;

#endif