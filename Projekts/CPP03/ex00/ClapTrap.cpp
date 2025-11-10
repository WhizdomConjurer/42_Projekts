/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ClapTrap.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 12:11:31 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/08 12:45:38 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ClapTrap.hpp"

// ===== Canonical Form =====

ClapTrap::ClapTrap()
    : _name("default"), _hitPoints(10), _energyPoints(10), _attackDamage(0)
{
    std::cout << C_CYAN << "ClapTrap default constructor called" << C_RESET << std::endl;
    std::cout << C_BLUE << "Initialized with "
              << "HP: " << _hitPoints
              << ", Energy: " << _energyPoints
              << ", Damage: " << _attackDamage
              << C_RESET << std::endl;
}

ClapTrap::ClapTrap(const std::string &name)
    : _name(name), _hitPoints(10), _energyPoints(10), _attackDamage(0)
{
    std::cout << C_CYAN << "ClapTrap constructor called for "
              << C_BOLD << _name << C_RESET << std::endl;
    std::cout << C_BLUE << "Initialized with "
              << "HP: " << _hitPoints
              << ", Energy: " << _energyPoints
              << ", Damage: " << _attackDamage
              << C_RESET << std::endl;
}

ClapTrap::ClapTrap(const ClapTrap &other)
    : _name(other._name),
      _hitPoints(other._hitPoints),
      _energyPoints(other._energyPoints),
      _attackDamage(other._attackDamage)
{
    std::cout << C_YELLOW << "ClapTrap copy constructor called for "
              << C_BOLD << _name << C_RESET << std::endl;
    std::cout << C_BLUE << "Copied with "
              << "HP: " << _hitPoints
              << ", Energy: " << _energyPoints
              << ", Damage: " << _attackDamage
              << C_RESET << std::endl;
}

ClapTrap& ClapTrap::operator=(const ClapTrap &other)
{
    if (this != &other)
    {
        _name         = other._name;
        _hitPoints    = other._hitPoints;
        _energyPoints = other._energyPoints;
        _attackDamage = other._attackDamage;
    }
    std::cout << C_YELLOW << "ClapTrap copy assignment operator called for "
              << C_BOLD << _name << C_RESET << std::endl;
    std::cout << C_BLUE << "Assigned with "
              << "HP: " << _hitPoints
              << ", Energy: " << _energyPoints
              << ", Damage: " << _attackDamage
              << C_RESET << std::endl;
    return *this;
}

ClapTrap::~ClapTrap()
{
    std::cout << C_RED << "ClapTrap destructor called for "
              << C_BOLD << _name << C_RESET << std::endl;
}

// ===== Aktionen =====

void ClapTrap::attack(const std::string &target)
{
    if (_hitPoints == 0)
    {
        std::cout << C_RED << "ClapTrap " << _name
                  << " is destroyed and cannot attack!" << C_RESET << std::endl;
        return;
    }
    if (_energyPoints == 0)
    {
        std::cout << C_RED << "ClapTrap " << _name
                  << " has no energy left to attack!" << C_RESET << std::endl;
        return;
    }
    --_energyPoints;
    std::cout << C_GREEN << "ClapTrap " << _name
              << " attacks " << target
              << ", causing " << _attackDamage
              << " points of damage!" << C_RESET << std::endl;

    std::cout << C_YELLOW << "Energy left: " << _energyPoints << C_RESET << std::endl;
}

void ClapTrap::takeDamage(unsigned int amount)
{
    if (_hitPoints == 0)
    {
        std::cout << C_RED << "ClapTrap " << _name
                  << " is already destroyed!" << C_RESET << std::endl;
        return;
    }
    if (amount >= _hitPoints)
        _hitPoints = 0;
    else
        _hitPoints -= amount;

    std::cout << C_MAGENTA << "ClapTrap " << _name
              << " takes " << amount
              << " points of damage! (HP: " << _hitPoints << ")"
              << C_RESET << std::endl;
}

void ClapTrap::beRepaired(unsigned int amount)
{
    if (_hitPoints == 0)
    {
        std::cout << C_RED << "ClapTrap " << _name
                  << " is destroyed and cannot be repaired!" << C_RESET << std::endl;
        return;
    }
    if (_energyPoints == 0)
    {
        std::cout << C_RED << "ClapTrap " << _name
                  << " has no energy left to repair!" << C_RESET << std::endl;
        return;
    }
    --_energyPoints;
    _hitPoints += amount;

    std::cout << C_BLUE << "ClapTrap " << _name
              << " repairs itself, restoring "
              << amount << " hit points (HP: " << _hitPoints << ")"
              << C_RESET << std::endl;

    std::cout << C_YELLOW << "Energy left: " << _energyPoints << C_RESET << std::endl;
}
