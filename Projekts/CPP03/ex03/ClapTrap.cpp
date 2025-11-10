/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ClapTrap.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 12:11:31 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/08 13:00:29 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ClapTrap.hpp"

// ===== (1) Defaultkonstruktor =====
ClapTrap::ClapTrap()
    : _name("default"), _hitPoints(10), _energyPoints(10), _attackDamage(0) // <- 0 statt 20
{
    std::cout << C_CYAN << "[ClapTrap] default constructor" << C_RESET << std::endl;
    std::cout << C_BLUE << "Init -> HP:" << _hitPoints
              << " EN:" << _energyPoints
              << " DMG:" << _attackDamage
              << C_RESET << std::endl;
}

// ===== (2) Named-Konstruktor =====
ClapTrap::ClapTrap(const std::string &name)
    : _name(name), _hitPoints(10), _energyPoints(10), _attackDamage(0)
{
    std::cout << C_CYAN << "[ClapTrap] constructor for "
              << C_BOLD << _name << C_RESET << std::endl;
    std::cout << C_BLUE << "Init -> HP:" << _hitPoints
              << " EN:" << _energyPoints
              << " DMG:" << _attackDamage
              << C_RESET << std::endl;
}

// ===== (3) Kopierkonstruktor =====
ClapTrap::ClapTrap(const ClapTrap &other)
    : _name(other._name),
      _hitPoints(other._hitPoints),
      _energyPoints(other._energyPoints),
      _attackDamage(other._attackDamage)
{
    std::cout << C_YELLOW << "[ClapTrap] copy constructor for "
              << C_BOLD << _name << C_RESET << std::endl;
}

// ===== (4) Copy-Assignment-Operator =====
ClapTrap& ClapTrap::operator=(const ClapTrap &other)
{
    if (this != &other)
    {
        _name         = other._name;
        _hitPoints    = other._hitPoints;
        _energyPoints = other._energyPoints;
        _attackDamage = other._attackDamage;
    }
    std::cout << C_YELLOW << "[ClapTrap] copy assignment for "
              << C_BOLD << _name << C_RESET << std::endl;
    return *this;
}

// ===== (5) Destruktor =====
ClapTrap::~ClapTrap()
{
    std::cout << C_RED << "[ClapTrap] destructor for "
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
              << " points of damage!"
              << " (EN:" << _energyPoints << ")"
              << C_RESET << std::endl;
}

void ClapTrap::takeDamage(unsigned int amount)
{
    if (_hitPoints == 0)
    {
        std::cout << C_RED << "ClapTrap " << _name
                  << " is already destroyed!" << C_RESET << std::endl;
        return;
    }
    _hitPoints = (amount >= _hitPoints) ? 0 : (_hitPoints - amount);

    std::cout << C_MAGENTA << "ClapTrap " << _name
              << " takes " << amount
              << " damage (HP:" << _hitPoints << ")"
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
              << " repairs +" << amount << " (HP:" << _hitPoints
              << ", EN:" << _energyPoints << ")"
              << C_RESET << std::endl;
}

