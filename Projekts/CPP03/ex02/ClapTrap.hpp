/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ClapTrap.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 12:11:23 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/08 13:00:45 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLAPTRAP_HPP
# define CLAPTRAP_HPP

# include <iostream>
# include <string>

// ── Farben (reiner Komfort) ──────────────────────────────────────────────
# define C_RESET   "\x1b[0m"
# define C_BOLD    "\x1b[1m"
# define C_RED     "\x1b[31m"
# define C_GREEN   "\x1b[32m"
# define C_YELLOW  "\x1b[33m"
# define C_BLUE    "\x1b[34m"
# define C_MAGENTA "\x1b[35m"
# define C_CYAN    "\x1b[36m"

// ── Basis-Klasse: ClapTrap ───────────────────────────────────────────────
class ClapTrap
{
protected: // <-- erlaubt direkten Zugriff für abgeleitete Klassen (z.B. ScavTrap)
    std::string     _name;
    unsigned int    _hitPoints;
    unsigned int    _energyPoints;
    unsigned int    _attackDamage;

public:
    // ===== Orthodox Canonical Form (OCF) =====
    ClapTrap();                                  // (1) Defaultkonstruktor
    explicit ClapTrap(const std::string &name);  // (2) "Named"-Konstruktor
    ClapTrap(const ClapTrap &other);             // (3) Kopierkonstruktor
    ClapTrap& operator=(const ClapTrap &other);  // (4) Copy-Assignment-Operator
    ~ClapTrap();                                 // (5) Destruktor

    // ===== Aktionen =====
    void attack(const std::string &target);
    void takeDamage(unsigned int amount);
    void beRepaired(unsigned int amount);
};

#endif

