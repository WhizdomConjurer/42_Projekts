/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isalpha.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/10 15:23:50 by reriebsc          #+#    #+#             */
/*   Updated: 2025/03/10 16:24:46 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include "libft.h"

int	ft_isalpha(int x)
{
	if ((x > 64 && x < 91) || (x > 96 && x < 123))
		return (1);
	return (0);
}

// #include <stdio.h>

// int main(void)
// {
//     char test_chars[] = {'z', 'M', 'm', '0', '9', '!', '@', ' ', '\n'};
//     int num_tests = sizeof(test_chars) / sizeof(test_chars[0]);  
//     for (int i = 0; i < num_tests; i++)
//     {
//         char c = test_chars[i];
//         int result = ft_isalpha(c);
//         printf("ft_isalpha('%c') = %d\n", c, result);
//     }

//     return 0;
// }