/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   FragTrap.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 13:24:00 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/08 13:39:45 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "FragTrap.hpp"
#include <iostream>

// ===== Default constructor =====
FragTrap::FragTrap()
: ClapTrap("default")
{
    _hitPoints    = 100;
    _energyPoints = 100;
    _attackDamage = 30;

    std::cout << C_CYAN << "[FragTrap] default constructor called"
              << C_RESET << std::endl;
    std::cout << C_BLUE << "Init -> HP:" << _hitPoints
              << " EN:" << _energyPoints
              << " DMG:" << _attackDamage
              << C_RESET << std::endl;
}

// ===== Named constructor =====
FragTrap::FragTrap(const std::string &name)
: ClapTrap(name)
{
    _hitPoints    = 100;
    _energyPoints = 100;
    _attackDamage = 30;

    std::cout << C_CYAN << "[FragTrap] constructor called for "
              << C_BOLD << _name << C_RESET << std::endl;
    std::cout << C_BLUE << "Init -> HP:" << _hitPoints
              << " EN:" << _energyPoints
              << " DMG:" << _attackDamage
              << C_RESET << std::endl;
}

// ===== Copy constructor =====
FragTrap::FragTrap(const FragTrap &other)
: ClapTrap(other)
{
    std::cout << C_YELLOW << "[FragTrap] copy constructor called for "
              << C_BOLD << _name << C_RESET << std::endl;
}

// ===== Copy assignment operator =====
FragTrap& FragTrap::operator=(const FragTrap &other)
{
    if (this != &other)
        ClapTrap::operator=(other);

    std::cout << C_YELLOW << "[FragTrap] copy assignment operator called for "
              << C_BOLD << _name << C_RESET << std::endl;
    return *this;
}

// ===== Destructor =====
FragTrap::~FragTrap()
{
    std::cout << C_RED << "[FragTrap] destructor called for "
              << C_BOLD << _name << C_RESET << std::endl;
}

// ===== Attack (überschreibt ClapTrap) =====
void FragTrap::attack(const std::string &target)
{
    if (_hitPoints == 0)
    {
        std::cout << C_RED << "FragTrap " << _name
                  << " is destroyed and cannot attack!" << C_RESET << std::endl;
        return;
    }
    if (_energyPoints == 0)
    {
        std::cout << C_RED << "FragTrap " << _name
                  << " has no energy left to attack!" << C_RESET << std::endl;
        return;
    }
    --_energyPoints;
    std::cout << C_GREEN << "FragTrap " << _name
              << " blasts " << target
              << ", causing " << _attackDamage << " points of damage!"
              << " (EN:" << _energyPoints << ")"
              << C_RESET << std::endl;
}

// ===== Neue Spezialfähigkeit =====
void FragTrap::highFivesGuys()
{
    if (_hitPoints == 0)
    {
        std::cout << C_RED << "FragTrap " << _name
                  << " is destroyed and cannot request a high five!"
                  << C_RESET << std::endl;
        return;
    }
    std::cout << C_MAGENTA << "FragTrap " << _name
              << " requests a positive high five!"
              << C_RESET << std::endl;
}
