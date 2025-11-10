/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putstr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/12 14:15:20 by reriebsc          #+#    #+#             */
/*   Updated: 2025/03/12 17:19:21 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

// void	ft_puchar_fd(char c, int fd)
// {
// 	if (fd >= 0)
// 		write(fd, c, 1);
// }

void	ft_putstr_fd(char *s, int fd)
{
	int	x;

	x = 0;
	if (fd >= 0 && s)
	{
		while (s[x] != '\0')
		{
			ft_putchar_fd(s[x], fd);
			x++;
		}
	}
}
