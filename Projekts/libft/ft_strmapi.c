/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strmapi.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/12 15:43:08 by reriebsc          #+#    #+#             */
/*   Updated: 2025/03/12 17:34:58 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdlib.h>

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

char	*ft_strmapi(char const *s, char (*f)(unsigned int, char))
{
	int		x;
	char	*str;

	x = 0;
	if (!s || !f)
		return (NULL);
	str = (char *)malloc(sizeof(char) * (ft_strlen(s) + 1));
	if (!str)
		return (NULL);
	while (s[x])
	{
		str[x] = (*f)(x, s[x]);
		x++;
	}
	str[x] = '\0';
	return (str);
}

// #include "libft.h"
// #include <stdio.h>
// #include <stdlib.h>

// // Verbesserte Funktion zur Zeichenänderung
// char example_func(unsigned int index, char c)
// {
//     return (index % 2 == 0) ? c : c + 1;
// }

// void test_ft_strmapi(const char *input)
// {
//     printf("Original: \"%s\"\n", input);

//     char *result = ft_strmapi(input, example_func);

//     if (result)
//     {
//         printf("Modifiziert: \"%s\"\n", result);
//         free(result);
//     }
//     else
//     {
//         printf("Fehler: ft_strmapi hat NULL zurückgegeben!\n");
//     }
// }

// int main(void)
// {
//     test_ft_strmapi("Hello");
//     test_ft_strmapi("123456789");
//     test_ft_strmapi("libft");
//     test_ft_strmapi("");          
//     test_ft_strmapi(NULL);        

//     return 0;
// }