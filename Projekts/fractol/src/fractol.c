/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractol.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/21 12:01:35 by reriebsc          #+#    #+#             */
/*   Updated: 2025/05/25 12:22:44 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../fractol.h"

int	main(int argc, char **argv)
{
	t_fractol	fractol;

	if (argc < 2)
		ft_error();
	ft_init(&fractol, argc, argv);
	mlx_key_hook(fractol.mlx, ft_key_func, &fractol);
	mlx_scroll_hook(fractol.mlx, ft_func_scroll, &fractol);
	mlx_image_to_window(fractol.mlx, fractol.img, 0, 0);
	ft_draw_fractol(&fractol);
	mlx_loop(fractol.mlx);
	mlx_terminate(fractol.mlx);
	return (0);
}
