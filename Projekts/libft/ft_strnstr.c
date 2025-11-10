/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/12 08:43:20 by reriebsc          #+#    #+#             */
/*   Updated: 2025/03/12 09:07:40 by reriebsc         ###   ########.fr       */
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

// int	ft_memcmp(const void *s1, const void *s2, size_t n)
// {
// 	size_t		i;
// 	const char	*str1;
// 	const char	*str2;

// 	str1 = s1;
// 	str2 = s2;
// 	if (str1 == 0 && str2 == 0)
// 		return (0);
// 	i = 0;
// 	while (i < n)
// 	{
// 		if (str1[i] != str2[i])
// 			return ((unsigned char)str1[i] - (unsigned char)str2[i]);
// 		i++;
// 	}
// 	return (0);
// }

char	*ft_strnstr(const char *haystack, const char *needl, size_t len)
{
	size_t	len2;

	if (*needl == '\0')
		return ((char *)haystack);
	len2 = ft_strlen(needl);
	while (*haystack != '\0' && len-- >= len2)
	{
		if (*haystack == *needl && ft_memcmp(haystack, needl, len2) == 0)
			return ((char *)haystack);
		haystack++;
	}
	return (NULL);
}

//#include <stdio.h>

// int	main(void)
// {
// 	// Testfälle
// 	const char *haystack = "Hello, this is a simple string!";
// 	const char *needle1 = "simple";
// 	const char *needle2 = "Hello";
// 	const char *needle3 = "notfound";
// 	const char *needle4 = "";
// 	const char *needle5 = "string!";
// 	const char *needle6 = "simple string with extra characters";

// 	// Test 1: Normale Suche
// 	printf("Test 1: %s\n", ft_strnstr(haystack, needle1, 30)); 
// //Erwartet: "simple string!"

// 	// Test 2: Suche am Anfang
// 	printf("Test 2: %s\n", ft_strnstr(haystack, needle2, 10)); 
// //Erwartet: "Hello, this is a simple string!"

// 	// Test 3: Needle nicht gefunden
// 	printf("Test 3: %s\n", ft_strnstr(haystack, needle3, 30)); 
// //Erwartet: (null)

// 	// Test 4: Leeres Needle
// 	printf("Test 4: %s\n", ft_strnstr(haystack, needle4, 30)); 
// //Erwartet: "Hello, this is a simple string!"

// 	// Test 5: Needle am Ende
// 	printf("Test 5: %s\n", ft_strnstr(haystack, needle5, 31)); 
// //Erwartet: "string!"

// 	// Test 6: Needle zu groß
// 	printf("Test 6: %s\n", ft_strnstr(haystack, needle6, 30)); 
// //Erwartet: (null)

// 	// Test 7: Begrenzte Länge
// 	printf("Test 7: %s\n", ft_strnstr(haystack, needle1, 10)); 
// //Erwartet: (null)

// 	return 0;
// }