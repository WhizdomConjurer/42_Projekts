/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/12 10:16:36 by reriebsc          #+#    #+#             */
/*   Updated: 2025/03/14 12:34:43 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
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

// void	*ft_memcpy(void *dst, const void *src, size_t n)
// {
// 	unsigned char		*d;
// 	const unsigned char	*s;

// 	d = (unsigned char *)dst;
// 	s = (unsigned char *)src;
// 	if (!src || dst == src)
// 		return (dst);
// 	while (n--)
// 	{
// 		*d++ = *s++;
// 	}
// 	return (dst);
// }

// void	*ft_memmove(void *dst, const void *src, size_t len)
// {
// 	unsigned char		*d;
// 	const unsigned char	*s;
// 	size_t				i;

// 	if (dst == NULL && src == NULL)
// 		return (NULL);
// 	d = (unsigned char *)dst;
// 	s = (const unsigned char *)src;
// 	i = len;
// 	if (dst > src)
// 	{
// 		while (i > 0)
// 		{
// 			d[i - 1] = s[i - 1];
// 			i--;
// 		}
// 	}
// 	else if (dst < src)
// 		ft_memcpy(dst, src, len);
// 	return (d);
// }

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*str;
	size_t	len_s;

	if (!s)
		return (NULL);
	len_s = ft_strlen(s);
	if (len > len_s)
		len = len_s;
	if (start > len_s)
		start = len_s;
	if (start + len > len_s)
		len = len_s - start;
	str = (char *)malloc(sizeof(char) * (len + 1));
	if (!str)
		return (NULL);
	ft_memmove(str, s + start, len);
	str[len] = '\0';
	return (str);
}

// #include <stdio.h>
// #include <stdlib.h>
// #include "libft.h"

// int main()
// {
//     char *s = "Hello, World!";
//     char *sub;

//     // Test 1: Normaler Fall
//     sub = ft_substr(s, 7, 5);
//     printf("Test 1: %s\n", sub);
//     free(sub);

//     // Test 2: Start außerhalb des Strings
//     sub = ft_substr(s, 20, 5);
//     printf("Test 2: %s\n", sub);
//     free(sub);

//     // Test 3: Länge größer als verbleibender String
//     sub = ft_substr(s, 7, 20);
//     printf("Test 3: %s\n", sub);
//     free(sub);

//     // Test 4: Start bei 0, ganze Länge
//     sub = ft_substr(s, 0, ft_strlen(s));
//     printf("Test 4: %s\n", sub);
//     free(sub);

//     // Test 5: Leerstring als Eingabe
//     sub = ft_substr("", 0, 5);
//     printf("Test 5: %s\n", sub);
//     free(sub);

//     return 0;
// }