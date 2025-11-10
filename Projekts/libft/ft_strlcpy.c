/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcpy.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 09:09:44 by reriebsc          #+#    #+#             */
/*   Updated: 2025/03/11 10:09:03 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include "libft.h"

// size_t	ft_strlen(const char *str)
// {
// 	size_t	len;

// 	if (!str)
// 		return (-1);
// 	len = 0;
// 	while (str[len])
// 		len++;
// 	return (len);
// }

size_t	ft_strlcpy(char *dst, const char *src, size_t dstsize)
{
	size_t	i;
	size_t	x;

	i = ft_strlen(src);
	x = 0;
	if (dstsize > 0)
	{
		while (x < (dstsize - 1) && src[x] != '\0')
		{
			dst[x] = src[x];
			x++;
		}
		dst[x] = '\0';
	}
	return (i);
}

// #include <stdio.h>
// #include <string.h>

// int main(void)
// {
// 	// Test für ft_strlen
// 	const char *test_str1 = "Hallo Welt!";
// 	const char *test_str2 = "";
// 	const char *test_str3 = NULL;

// 	printf("Test ft_strlen:\n");
// 	printf("Länge von '%s': %zu\n", test_str1, ft_strlen(test_str1));
// 	printf("Länge von leerem String: %zu\n", ft_strlen(test_str2));
// 	printf("Länge von NULL: %zu\n\n", ft_strlen(test_str3));

// 	// Test für ft_strlcpy
// 	char src[] = "Beispieltext";
// 	char dst[20];
// 	size_t dstsize = sizeof(dst);

// 	printf("Test ft_strlcpy:\n");
// 	size_t copied = ft_strlcpy(dst, src, dstsize);
// 	printf("Quelle: '%s'\n", src);
// 	printf("Kopie: '%s'\n", dst);
// 	printf("Zurückgegebene Länge: %zu\n", copied);

// 	// Weitere Tests mit kleineren Zielgrößen
// 	char small_dst[5];
// 	copied = ft_strlcpy(small_dst, src, sizeof(small_dst));
// 	printf("\nTest mit kleinerem Zielpuffer:\n");
// 	printf("Quelle: '%s'\n", src);
// 	printf("Kopie: '%s'\n", small_dst);
// 	printf("Zurückgegebene Länge: %zu\n", copied);

// 	return 0;
// }