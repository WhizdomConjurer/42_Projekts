/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 08:24:03 by reriebsc          #+#    #+#             */
/*   Updated: 2025/03/11 09:08:44 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include "libft.h"

void	*ft_memmove(void *dst, const void *src, size_t len)
{
	unsigned char		*d;
	const unsigned char	*s;
	size_t				i;

	if (dst == NULL && src == NULL)
		return (NULL);
	d = (unsigned char *)dst;
	s = (const unsigned char *)src;
	i = len;
	if (dst > src)
	{
		while (i > 0)
		{
			d[i - 1] = s[i - 1];
			i--;
		}
	}
	else if (dst < src)
		ft_memcpy(dst, src, len);
	return (d);
}

// #include <stdio.h>
// #include <string.h>

// int main() {
//     char buffer1[20] = "Hello, World!";

//     printf("Vorher:  %s\n", buffer1);

//     // Kritischer Test: `dst` liegt NACH `src` 
//		//→ könnte Überschreibung verursachen
//     ft_memmove(buffer1 + 1, buffer1, 13);

//     printf("Nachher: %s\n", buffer1);

//     return 0;
// }
