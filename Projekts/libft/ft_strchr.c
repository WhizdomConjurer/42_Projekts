/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 10:45:42 by reriebsc          #+#    #+#             */
/*   Updated: 2025/03/11 11:31:34 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include "libft.h"

char	*ft_strchr(const char *s, int c)
{
	char	*str;
	char	ch;

	str = (char *)s;
	ch = c;
	while (*str != '\0')
	{
		if (*str == ch)
			return ((char *)str);
		str++;
	}
	if (ch == '\0')
		return ((char *)str);
	return (NULL);
}

// int main() {
//     const char *string = "Hello, World!";
//     char target = 'o';

//     char *result = ft_strchr(string, target);

//     if (result != NULL) {
//         printf("Das Zeichen '%c' wurde gefunden: %s\n", target, result);
//     } else {
//         printf("Das Zeichen '%c' wurde nicht gefunden.\n", target);
//     }

//     // Test mit dem Nullterminator
//     target = '\0';
//     result = ft_strchr(string, target);

//     if (result != NULL) {
//         printf("Das Nullterminator wurde gefunden: %s\n", result);
//     } else {
//         printf("Das Nullterminator wurde nicht gefunden.\n");
//     }

//     return 0;
// }