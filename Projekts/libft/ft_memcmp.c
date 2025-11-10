/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 12:05:42 by reriebsc          #+#    #+#             */
/*   Updated: 2025/03/11 12:53:58 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include "libft.h"

int	ft_memcmp(const void *s1, const void *s2, size_t n)
{
	size_t		i;
	const char	*str1;
	const char	*str2;

	str1 = s1;
	str2 = s2;
	if (str1 == 0 && str2 == 0)
		return (0);
	i = 0;
	while (i < n)
	{
		if (str1[i] != str2[i])
			return ((unsigned char)str1[i] - (unsigned char)str2[i]);
		i++;
	}
	return (0);
}

// #include <stdio.h> // Für printf

// int main() {
//     char arr1[] = "Hello, World!";
//     char arr2[] = "Hello, World!";
//     char arr3[] = "Hello, Earth!";

//     size_t n = 13; // Anzahl der zu vergleichenden Bytes
//     int result1 = ft_memcmp(arr1, arr2, n);
//     int result2 = ft_memcmp(arr1, arr3, n);
//     int result3 = ft_memcmp(arr3, arr1, n);

//     printf("Result1 (arr1 vs arr2): %d\n", result1); // Erwartet: 0
//     printf("Result2 (arr1 vs arr3): %d\n", result2);
// //Erwartet: > 0 (Unterschied in 'W' vs 'E')
//     printf("Result3 (arr3 vs arr1): %d\n", result3); 
// //Erwartet: < 0 (Unterschied in 'E' vs 'W')

//     return 0;
// }