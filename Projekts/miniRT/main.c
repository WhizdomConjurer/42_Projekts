/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 15:39:49 by reriebsc          #+#    #+#             */
/*   Updated: 2025/10/07 18:40:06 by ghodges          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Includes/minirt.h"

void	print_vect(t_float_v3 v, const char *name)
{
	if (name)
		printf("%s: ", name);
	printf("(%.2f, %.2f, %.2f)\n", v.x, v.y, v.z);
}

bool	rt_create_thread_context(t_rt_minirt *base, size_t thread_count);
void	rt_remove_thread_context(t_rt_minirt *base);

int	main(int ac, char **av)
{
	t_rt_minirt	minirt;
	size_t		thread_count;
	char		*path;

	minirt.l_nbr = 0;
	ft_bzero(&minirt, sizeof(t_rt_minirt));
	minirt.ambient.ratio = -1;
	minirt.viewport.fov = -1;
	thread_count = 0;
	if (ac > 2)
		thread_count = ft_atoi(av[2]);
	if (!rt_create_thread_context(&minirt, thread_count))
		return (1);
	path = NULL;
	if (ac > 1)
		path = av[1];
	if (rt_file_open(&minirt, path) && rt_init(&minirt))
		mlx_loop(minirt.instance);
	rt_remove_thread_context(&minirt);
	rt_clear(&minirt);
	return (0);
}
