/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/12 12:04:01 by reriebsc          #+#    #+#             */
/*   Updated: 2025/03/12 15:52:21 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include "libft.h"
#include <stdlib.h>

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

// char	*ft_strchr(const char *s, int c)
// {
// 	char	*str;
// 	char	ch;

// 	str = (char *)s;
// 	ch = c;
// 	while (*str != '\0')
// 	{
// 		if (*str == ch)
// 			return ((char *)str);
// 		str++;
// 	}
// 	if (ch == '\0')
// 		return ((char *)str);
// 	return (NULL);
// }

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

// char	*ft_substr(char const *s, unsigned int start, size_t len)
// {
// 	char	*str;
// 	size_t	len_s;

// 	len_s = ft_strlen(s);
// 	str = (char *)malloc(sizeof (char) * len +1);
// 	if (!str || s == NULL)
// 		return (NULL);
// 	if (len > len_s)
// 		len = len_s;
// 	if (start > len_s)
// 		start = len_s;
// 	if (start + len > len_s)
// 		len = len_s - start;
// 	ft_memmove(str, s + start, len);
// 	str[len] = '\0';
// 	return (str);
// }

char	*ft_strtrim(char const *s1, char const *set)
{
	size_t		size_str;
	char		*str;

	if (!s1 || !set)
		return (NULL);
	while (*s1 && ft_strchr(set, *s1))
		s1++;
	size_str = ft_strlen(s1);
	while (size_str && ft_strchr(set, s1[size_str - 1]))
		size_str--;
	str = ft_substr(s1, 0, size_str);
	return (str);
}

// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>

// void test_ft_strtrim(const char *s1, const char *set, const char *expected)
// {
//     char *result = ft_strtrim(s1, set);

//     printf("Input String: \"%s\"\n", s1);
//     printf("Trim Set: \"%s\"\n", set);
//     printf("Expected Output: \"%s\"\n", expected);
//     printf("Actual Output:   \"%s\"\n", result ? result : "NULL");

//     if ((expected == NULL && result == NULL)
//            || (expected && result && strcmp(result, expected) == 0))
//         printf(" ✅ Test Passed!\n");
//     else
//         printf(" ❌ Test Failed!\n");

//     free(result);
//     printf("--------------------------------------------------\n");
// }

// int main(void)
// {
//     printf("Running tests for ft_strtrim...\n\n");

//     // Verschiedene Testfälle für ft_strtrim
//     test_ft_strtrim("   hello world   ", " ", "hello world");   
//     test_ft_strtrim("xxxyhelloxyx", "xy", "hello");             
//     test_ft_strtrim("...trim this...", ".", "trim this");       
//     test_ft_strtrim("123456789", "987654321", "");              
//     test_ft_strtrim("test", "", "test");                        
//     test_ft_strtrim("", "xyz", "");                             
//     test_ft_strtrim("     ", " ", "");                          
//     test_ft_strtrim(NULL, " ", NULL);                           
//     test_ft_strtrim("hello", NULL, NULL);                       

//     return 0;
// }