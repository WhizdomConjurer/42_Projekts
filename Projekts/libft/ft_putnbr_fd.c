/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/12 15:15:34 by reriebsc          #+#    #+#             */
/*   Updated: 2025/03/12 17:32:15 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include "libft.h"

// void	ft_putchar_fd(char c, int fd)
// {
// 	if (fd >= 0)
// 		write(fd, &c, 1);
// }

void	ft_putnbr_fd(int n, int fd)
{
	long int	nb;

	nb = n;
	if (nb == -2147483648)
	{
		write(fd, "-2147483648", 11);
		return ;
	}
	if (nb < 0)
	{
		nb = nb * (-1);
		ft_putchar_fd('-', fd);
	}
	if (nb > 9)
	{
		ft_putnbr_fd(nb / 10, fd);
		ft_putchar_fd((nb % 10) + 48, fd);
	}
	else
		ft_putchar_fd((nb % 10) + 48, fd);
}

// #include <fcntl.h>
// #include <stdio.h>

// void test_ft_putnbr_fd(int n)
// {
//     printf("Test: ft_putnbr_fd(%d): ", n);
//     ft_putnbr_fd(n, 1); // 1 = Standardausgabe (Terminal)
//     printf("\n");
// }

// int main(void)
// {
//     test_ft_putnbr_fd(0);
//     test_ft_putnbr_fd(42);
//     test_ft_putnbr_fd(-42);
//     test_ft_putnbr_fd(2147483647);
//     test_ft_putnbr_fd(-2147483648);
//     test_ft_putnbr_fd(123456789);
//     return (0);
// }