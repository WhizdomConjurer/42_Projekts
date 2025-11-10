/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 10:22:17 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/06 14:59:02 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <string>
#include <iostream>


int main(void)
{
	std::string string = "HI THIS IS BRAIN";
	std::string *stringPRT = &string;
	std::string &stringREF = string;

	std::cout << "The memory address of the string variable: " << &string    << std::endl;
	std::cout << "The memory address held by stringPTR:      " << stringPRT  << std::endl;
	std::cout << "The memory address held by stringREF:      " << &stringREF << std::endl;
	std::cout << std::endl;
	std::cout << "The value of the string variable:          " << string     << std::endl;
	std::cout << "The value pointed to by stringPTR:         " << *stringPRT << std::endl;
	std::cout << "The value pointed to by stringREF:         " << stringREF  << std::endl;

	return (0);
}
