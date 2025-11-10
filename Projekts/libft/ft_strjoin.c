/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/12 11:39:48 by reriebsc          #+#    #+#             */
/*   Updated: 2025/03/12 12:03:21 by reriebsc         ###   ########.fr       */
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

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*str;
	int		s1_len;
	size_t	i;

	s1_len = ft_strlen(s1);
	i = -1;
	if (!s1 || !s2)
		return (NULL);
	str = (char *)malloc((sizeof (char)) * (s1_len + ft_strlen(s2) + 1));
	if (!str)
		return (NULL);
	while (s1[++i])
		str[i] = s1[i];
	i = -1;
	while (s2[++i])
		str[s1_len + i] = s2[i];
	str[s1_len + i] = '\0';
	return (str);
}

// #include <stdio.h>
// int main(void)
// {
// 	char *s1 = "Hello, ";
// 	char *s2 = "World!";
// 	char *result;

// 	// Test ft_strjoin
// 	result = ft_strjoin(s1, s2);
// 	if (result)
// 	{
// 		printf("Result of ft_strjoin: \"%s\"\n", result);
// 		free(result); // Nicht vergessen: Speicher freigeben!
// 	}
// 	else
// 	{
//         printf("ft_strjoin returned NULL\n");
// 	}

// 	// Test mit NULL-Werten
// 	result = ft_strjoin(NULL, s2);
// 	if (!result)
// 		printf("ft_strjoin(NULL, s2) returned NULL as expected\n");

// 	result = ft_strjoin(s1, NULL);
// 	if (!result)
// 		printf("ft_strjoin(s1, NULL) returned NULL as expected\n");

// 	result = ft_strjoin(NULL, NULL);
// 	if (!result)
// 		printf("ft_strjoin(NULL, NULL) returned NULL as expected\n");

// 	return 0;
// }