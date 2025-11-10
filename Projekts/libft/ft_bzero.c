/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bzero.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/10 16:46:12 by reriebsc          #+#    #+#             */
/*   Updated: 2025/03/12 17:48:55 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include "libft.h"

void	ft_bzero(void *s, size_t n)
{
	unsigned char	*ptr;
	size_t			i;

	i = 0;
	ptr = (unsigned char *)s;
	while (n--)
	{
		ptr[i++] = 0;
	}
}

// #include <stdio.h>

// int main() {
// 	char buffer[10] = "Hello";

// 	ft_bzero(buffer, 5); // Setzt die ersten 5 Bytes von `buffer` auf 0

// 	for (int i = 0; i < 10; i++) {
// 		printf("%d ", buffer[i]); // Ausgabe zeigt 0 für die ersten 5 Elemente
// 	}
// 	return 0;
// }