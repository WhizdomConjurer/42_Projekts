/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlen.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/10 15:25:54 by reriebsc          #+#    #+#             */
/*   Updated: 2025/03/12 18:03:05 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "libft.h"

size_t	ft_strlen(const char *str)
{
	size_t	len;

	len = 0;
	while (str[len])
		len++;
	return (len);
}

// int main(void)
// {
//     // Testfälle
//     const char *test1 = "Hello, World!";
//     const char *test2 = "";
//     const char *test3 = "42";
//     const char *test4 = "Ein etwas längerer String zum Testen.";
//     const char *test5 = NULL;

//     // Ausgabe der Testergebnisse
//     printf("Länge von \"%s\": %zu\n", test1, ft_strlen(test1));
//     printf("Länge von \"%s\": %zu\n", test2, ft_strlen(test2));
//     printf("Länge von \"%s\": %zu\n", test3, ft_strlen(test3));
//     printf("Länge von \"%s\": %zu\n", test4, ft_strlen(test4));
//     printf("Länge von NULL: %zu\n", ft_strlen(test5));

//     return 0;
// }
