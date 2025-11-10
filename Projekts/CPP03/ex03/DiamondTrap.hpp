/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   DiamondTrap.hpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 13:55:56 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/08 14:10:19 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DIAMONDTRAP_HPP
# define DIAMONDTRAP_HPP

# include "ScavTrap.hpp"
# include "FragTrap.hpp"

class DiamondTrap : public ScavTrap, public FragTrap
{
	private:
	    std::string name;
	
	public:
	    // ===== Orthodox Canonical Form =====
	    DiamondTrap();                               // Default-Konstruktor
	    DiamondTrap(const std::string &name); // Named-Konstruktor
	    DiamondTrap(const DiamondTrap &other);       // Copy-Konstruktor
	    DiamondTrap& operator=(const DiamondTrap &other); // Copy-Assignment
	    ~DiamondTrap();                              // Destruktor
	
	    // ===== Aktionen =====
	    using ScavTrap::attack; // explizit ScavTrap::attack bevorzugen
	    void whoAmI();
};

#endif
