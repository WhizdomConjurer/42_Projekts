/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcpy.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/10 16:54:52 by reriebsc          #+#    #+#             */
/*   Updated: 2025/03/12 18:04:37 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include "libft.h"

void	*ft_memcpy(void *dst, const void *src, size_t n)
{
	unsigned char		*d;
	const unsigned char	*s;

	d = (unsigned char *)dst;
	s = (unsigned char *)src;
	if (!n || dst == src)
		return (dst);
	while (n--)
	{
		*d++ = *s++;
	}
	return (dst);
}

// void	*ft_memcpy(void *dest, const void *src, size_t size)
// {
// 	unsigned char		*d;
// 	const unsigned char	*s;

// 	d = (unsigned char *)dest;
// 	s = (const unsigned char *)src;
// 	if (!size || dest == src)
// 		return (dest);
// 	while (size--)
// 		*d++ = *s++;
// 	return (dest);
// }

//#include <stdio.h>
// #include <string.h>

// int main() {
//     char src[] = "Hallo, Welt!";
//     char dest[20];

//     ft_memcpy(dest, src, strlen(src) + 1); 
// +1 für das Nullterminierungszeichen

//     printf("Quelle: %s\n", src);
//     printf("Ziel: %s\n", dest);

//     return 0;
// }