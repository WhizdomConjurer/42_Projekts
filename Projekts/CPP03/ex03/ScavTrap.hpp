/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScavTrap.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 13:02:47 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/08 16:09:01 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SCAVTRAP_HPP
# define SCAVTRAP_HPP

# include "ClapTrap.hpp"

// ── Abgeleitete Klasse: ScavTrap ──────────────────────────────────────────
class ScavTrap : virtual public ClapTrap
{
public:
    // ===== Orthodox Canonical Form =====
    ScavTrap();                                 // Default constructor
    explicit ScavTrap(const std::string &name); // Named constructor
    ScavTrap(const ScavTrap &other);            // Copy constructor
    ScavTrap& operator=(const ScavTrap &other); // Copy assignment operator
    ~ScavTrap();                                // Destructor

    // ===== Aktionen =====
    void attack(const std::string &target); // überschreibt ClapTrap::attack
    void guardGate();                       // spezielle Fähigkeit
};

#endif
