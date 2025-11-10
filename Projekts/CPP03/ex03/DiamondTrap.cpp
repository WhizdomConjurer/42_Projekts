/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   DiamondTrap.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 13:56:12 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/08 14:17:21 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "DiamondTrap.hpp"
#include <iostream>

// ===== Default-Konstruktor =====
DiamondTrap::DiamondTrap()
: ClapTrap("default_clap_name")   // virtueller Basisteil initialisiert (bei virtual inheritance)
, ScavTrap("default")
, FragTrap("default")
, name("default")
{
    // Kombi laut Aufgabe: HP & DMG von FragTrap, EN von ScavTrap
    _hitPoints    = 100; // FragTrap
    _energyPoints = 50;  // ScavTrap
    _attackDamage = 30;  // FragTrap

    std::cout << C_CYAN << "[DiamondTrap] default constructor" << C_RESET << std::endl;
    std::cout << C_BLUE  << "Init -> name:" << name
              << " | ClapTrap::name:" << ClapTrap::_name
              << " | HP:" << _hitPoints
              << " EN:" << _energyPoints
              << " DMG:" << _attackDamage
              << C_RESET << std::endl;
}

// ===== Named-Konstruktor =====
DiamondTrap::DiamondTrap(const std::string &n)
: ClapTrap(n + "_clap_name")
, ScavTrap(n)
, FragTrap(n)
, name(n)
{
    _hitPoints    = 100; // FragTrap
    _energyPoints = 50;  // ScavTrap
    _attackDamage = 30;  // FragTrap

    std::cout << C_CYAN << "[DiamondTrap] constructor for "
              << C_BOLD << name << C_RESET << std::endl;
    std::cout << C_BLUE  << "Init -> name:" << name
              << " | ClapTrap::name:" << ClapTrap::_name
              << " | HP:" << _hitPoints
              << " EN:" << _energyPoints
              << " DMG:" << _attackDamage
              << C_RESET << std::endl;
}

// ===== Kopierkonstruktor =====
DiamondTrap::DiamondTrap(const DiamondTrap &other)
: ClapTrap(other)
, ScavTrap(other)
, FragTrap(other)
, name(other.name)
{
    std::cout << C_YELLOW << "[DiamondTrap] copy constructor for "
              << C_BOLD << name << C_RESET << std::endl;
}

// ===== Copy-Assignment-Operator =====
DiamondTrap& DiamondTrap::operator=(const DiamondTrap &other)
{
    if (this != &other)
    {
        ClapTrap::operator=(other);
        ScavTrap::operator=(other);
        FragTrap::operator=(other);
        name = other.name;
    }
    std::cout << C_YELLOW << "[DiamondTrap] copy assignment for "
              << C_BOLD << name << C_RESET << std::endl;
    return *this;
}

// ===== Destruktor =====
DiamondTrap::~DiamondTrap()
{
    std::cout << C_RED << "[DiamondTrap] destructor for "
              << C_BOLD << name << C_RESET << std::endl;
}

// ===== Attack =====
// Nutzt die ScavTrap-Variante. 
// HINWEIS: Wenn du im Header `using ScavTrap::attack;` hast, DANN diese Funktion hier LÖSCHEN!
//void DiamondTrap::attack(const std::string &target)
//{
//    ScavTrap::attack(target);
//}

// ===== whoAmI (zeigt beide Namen) =====
void DiamondTrap::whoAmI()
{
    if (_hitPoints == 0)
    {
        std::cout << C_RED << "DiamondTrap " << name
                  << " is destroyed and has no identity crisis left!"
                  << C_RESET << std::endl;
        return;
    }

    std::cout << C_MAGENTA << "[whoAmI] My name is "
              << C_BOLD << name << C_RESET
              << C_MAGENTA << " and my ClapTrap name is "
              << C_BOLD << ClapTrap::_name << C_RESET << std::endl;
}

