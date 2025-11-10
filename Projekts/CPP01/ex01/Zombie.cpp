/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Zombie.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 10:01:24 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/06 14:12:29 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Zombie.hpp"

Zombie::Zombie() {}

Zombie::Zombie(const std::string& name) : _name(name)
{
    std::cout << C_BOLD << C_GREEN
              << "Zombie \"" << _name << "\" created"
              << C_RESET << std::endl;
}


Zombie::~Zombie() 
{
    std::cout << C_BOLD << C_RED
              << "Zombie \"" << _name << "\" destroyed"
              << C_RESET << std::endl;
}
    
void Zombie::announce() const 
{
    std::cout << C_BOLD << C_YELLOW << _name
              << C_RESET << ": "
              << C_CYAN << "BraiiiiiiinnnzzzZ..."
              << C_RESET << std::endl;
}

//void Zombie::setName(const std::string& n) 
//{
//    _name = n;
//}
