/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   megaphone.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/23 09:53:38 by reriebsc          #+#    #+#             */
/*   Updated: 2025/08/23 10:17:09 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <cctype>

void	print_args(char *arg)
{
	for (size_t i = 0; arg[i]; i++)
	{
		if (std::isalpha(arg[i]))
			std::cout << static_cast<char>(std::toupper(arg[i]));
		else
			std::cout << arg[i];
	}
}

int	main(int ac, char **av)
{
	
	if(ac == 1)
	std::cout << "* LOUD AND UNBEARABLE FEEDBACK NOISE *";
	
	else
	{
		for (int i = 1; i < ac; i++)
		{
			print_args(av[i]);
		}
	}
	
	std::cout << std::endl;
	return 0;
}
