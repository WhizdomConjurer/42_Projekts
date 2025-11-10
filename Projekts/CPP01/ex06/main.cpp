/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 15:53:16 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/06 16:31:49 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Harl.hpp"

int main (int argc, char **argv)
{
	std::string level;
	Harl harl;
	
	if (argc != 2)
	{
		std::cout << C_RED << "Wrong number of arguments!\n << C_RESET" << std::endl;;
		return (0);
	}
	level = argv[1];
	harl.complain(level);
	return (0);
}
