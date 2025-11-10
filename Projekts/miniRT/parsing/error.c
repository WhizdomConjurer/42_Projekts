/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 16:01:37 by reriebsc          #+#    #+#             */
/*   Updated: 2025/10/07 17:46:37 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/minirt.h"

int	ft_error_print(char *msg)
{
	ft_putstr_fd("Error: ", 2);
	ft_putstr_fd(msg, 2);
	ft_putendl_fd("", 2);
	return (1);
}

int	rt_error_parsing(char *msg, t_rt_minirt *minirt, char *line)
{
	ft_putstr_fd("Error: ", 2);
	ft_putstr_fd(msg, 2);
	printf("In line: %d\n %s\n", minirt->l_nbr, line);
	ft_putendl_fd("", 2);
	return (1);
}
