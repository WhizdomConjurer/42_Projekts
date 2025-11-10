/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_striteri.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/12 15:34:41 by reriebsc          #+#    #+#             */
/*   Updated: 2025/03/12 15:41:41 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_striteri(char *s, void (*f)(unsigned int, char*))
{
	int	i;

	i = 0;
	if (!s || !f)
		return ;
	while (s[i])
	{
		f(i, &s[i]);
		i++;
	}
}

// void	to_uppercase(unsigned int i, char *c)
// {
// 	i++;
// 	if (*c >= 'a' && *c <= 'z')
// 		*c -= 32;
// }

// /* Test-Funktion */
// void test_ft_striteri()
// {
// 	char str1[] = "hello world!";
// 	char str2[] = "libft test";

// 	printf("Vorher: %s\n", str1);
// 	ft_striteri(str1, to_uppercase);
// 	printf("Nachher: %s\n", str1);

// 	printf("Vorher: %s\n", str2);
// 	ft_striteri(str2, to_uppercase);
// 	printf("Nachher: %s\n", str2);
// }

// int main(void)
// {
// 	test_ft_striteri();
// 	return (0);
// }