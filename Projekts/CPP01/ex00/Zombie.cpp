/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Zombie.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/23 16:43:07 by reriebsc          #+#    #+#             */
/*   Updated: 2025/08/23 16:56:34 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Zombie.hpp"
#include <iostream>

// Konstruktor
Zombie::Zombie(std::string name) : _name(name)
{
    std::cout 
        << C_BOLD << C_GREEN 
        << "Zombie \"" << _name << "\" created"
        << C_RESET << std::endl;
}

// Destruktor
Zombie::~Zombie()
{
    std::cout 
        << C_BOLD << C_RED 
        << "Zombie \"" << _name << "\" destroyed"
        << C_RESET << std::endl;
}

// Methode announce
void Zombie::announce()
{
    std::cout 
        << C_BOLD << C_YELLOW 
        << _name 
        << C_RESET << ": " 
        << C_CYAN << "BraiiiiiiinnnzzzZ..." 
        << C_RESET << std::endl;
}
