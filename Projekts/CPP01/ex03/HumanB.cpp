/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   HumanB.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 11:44:13 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/06 15:15:00 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "HumanB.hpp"

static Weapon noWeapon("No weapon");

HumanB::HumanB(std::string name) : _name(name), _weapon(NULL)
{
}

HumanB::~HumanB()
{
}

void HumanB::attack()
{
    if (!_weapon)
    {
        std::cout << C_YELLOW << _name << C_RESET
                  << " has " << C_RED << "no weapon" << C_RESET
                  << std::endl;
        return;
    }

    std::cout << C_BOLD << C_GREEN << _name << C_RESET
              << " attacks with their "
              << C_CYAN << _weapon->getType() << C_RESET
              << std::endl;
}

void HumanB::setWeapon(Weapon &weapon)
{
    _weapon = &weapon;
}
