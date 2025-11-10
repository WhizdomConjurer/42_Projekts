/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 10:01:32 by reriebsc          #+#    #+#             */
/*   Updated: 2025/03/13 14:25:03 by reriebsc         ###   ########.fr       */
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

size_t	ft_strlcat(char *dst, const char *src, size_t dstsize)
{
	size_t	dst_len;
	size_t	x;
	size_t	src_len;

	x = 0;
	dst_len = 0;
	src_len = ft_strlen(src);
	while (dst_len < dstsize && dst[dst_len] != '\0')
		dst_len++;
	if (dstsize <= dst_len)
		return (dstsize + src_len);
	while (dst_len + x < dstsize - 1 && src[x] != '\0')
	{
		dst[dst_len + x] = src[x];
		x++;
	}
	if (dst_len + x < dstsize)
		dst[dst_len + x] = '\0';
	return (dst_len + src_len);
}

// int main()
// {
// 	char buffer[20] = "Hello";
// 	const char *to_add = " World!";
// 	size_t result;

// 	printf("Before: '%s'\n", buffer);

// 	// Teste strlcat
// 	result = ft_strlcat(buffer, to_add, sizeof(buffer));

// 	printf("After: '%s'\n", buffer);
// 	printf("Total length (would be): %zu\n", result);

// 	return (0);
// }
