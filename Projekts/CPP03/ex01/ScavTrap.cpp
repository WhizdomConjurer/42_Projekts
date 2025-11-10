/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScavTrap.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 13:04:31 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/08 13:13:49 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScavTrap.hpp"
#include <iostream>

// ===== Default constructor =====
ScavTrap::ScavTrap()
: ClapTrap("default")
{
    _hitPoints    = 100;
    _energyPoints = 50;
    _attackDamage = 20;

    std::cout << C_CYAN << "[ScavTrap] default constructor called"
              << C_RESET << std::endl;
    std::cout << C_BLUE << "Init -> HP:" << _hitPoints
              << " EN:" << _energyPoints
              << " DMG:" << _attackDamage
              << C_RESET << std::endl;
}

// ===== Named constructor =====
ScavTrap::ScavTrap(const std::string &name)
: ClapTrap(name)
{
    _hitPoints    = 100;
    _energyPoints = 50;
    _attackDamage = 20;

    std::cout << C_CYAN << "[ScavTrap] constructor called for "
              << C_BOLD << _name << C_RESET << std::endl;
    std::cout << C_BLUE << "Init -> HP:" << _hitPoints
              << " EN:" << _energyPoints
              << " DMG:" << _attackDamage
              << C_RESET << std::endl;
}

// ===== Copy constructor =====
ScavTrap::ScavTrap(const ScavTrap &other)
: ClapTrap(other)
{
    std::cout << C_YELLOW << "[ScavTrap] copy constructor called for "
              << C_BOLD << _name << C_RESET << std::endl;
}

// ===== Copy assignment operator =====
ScavTrap& ScavTrap::operator=(const ScavTrap &other)
{
    if (this != &other)
        ClapTrap::operator=(other);

    std::cout << C_YELLOW << "[ScavTrap] copy assignment operator called for "
              << C_BOLD << _name << C_RESET << std::endl;
    return *this;
}

// ===== Destructor =====
ScavTrap::~ScavTrap()
{
    std::cout << C_RED << "[ScavTrap] destructor called for "
              << C_BOLD << _name << C_RESET << std::endl;
}

// ===== Attack (überschreibt ClapTrap) =====
void ScavTrap::attack(const std::string &target)
{
    if (_hitPoints == 0)
    {
        std::cout << C_RED << "ScavTrap " << _name
                  << " is destroyed and cannot attack!" << C_RESET << std::endl;
        return;
    }
    if (_energyPoints == 0)
    {
        std::cout << C_RED << "ScavTrap " << _name
                  << " has no energy left to attack!" << C_RESET << std::endl;
        return;
    }
    --_energyPoints;
    std::cout << C_GREEN << "ScavTrap " << _name
              << " slashes " << target
              << ", causing " << _attackDamage << " points of damage!"
              << " (EN:" << _energyPoints << ")"
              << C_RESET << std::endl;
}

// ===== Neue Spezialfähigkeit =====
void ScavTrap::guardGate()
{
    if (_hitPoints == 0)
    {
        std::cout << C_RED << "ScavTrap " << _name
                  << " is destroyed and cannot enter Gatekeeper mode!"
                  << C_RESET << std::endl;
        return;
    }
    std::cout << C_MAGENTA << "ScavTrap " << _name
              << " is now in Gatekeeper mode!"
              << C_RESET << std::endl;
}
