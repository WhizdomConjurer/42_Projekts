/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/12 13:21:04 by reriebsc          #+#    #+#             */
/*   Updated: 2025/03/12 13:55:00 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include "libft.h"
#include <stdlib.h>

int	get_num_lengt(int n)
{
	int	length;

	length = 0;
	if (n <= 0)
		length++;
	while (n)
	{
		n /= 10;
		length++;
	}
	return (length);
}

char	*ft_itoa(int n)
{
	char	*str;
	int		len;
	long	num;

	len = get_num_lengt(n);
	str = (char *)malloc(sizeof(char) * (len + 1));
	if (!str)
		return (NULL);
	str[len] = '\0';
	num = n;
	if (num < 0)
	{
		str[0] = '-';
		num = -num;
	}
	if (num == 0)
		str[0] = '0';
	while (num > 0)
	{
		str[--len] = (num % 10) + '0';
		num /= 10;
	}
	return (str);
}

// #include <stdio.h>
// #include <stdlib.h>

// void test_ft_itoa(int n)
// {
//     char *result = ft_itoa(n);
//     if (result)
//     {
//         printf("ft_itoa(%d) = \"%s\"\n", n, result);
//         free(result); // Speicher freigeben
//     }
//     else
//     {
//         printf("ft_itoa(%d) = NULL (Fehler bei malloc)\n", n);
//     }
// }

// int main(void)
// {
//     // Verschiedene Testfälle
//     test_ft_itoa(0);
//     test_ft_itoa(42);
//     test_ft_itoa(-42);
//     test_ft_itoa(123456);
//     test_ft_itoa(-123456);
//     test_ft_itoa(2147483647);  // Maximaler int-Wert
//     test_ft_itoa(-2147483648); // Minimaler int-Wert

//     return 0;
// }