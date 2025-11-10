/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   FragTrap.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 13:23:35 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/08 14:13:27 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FRAGTRAP_HPP
# define FRAGTRAP_HPP

# include "ClapTrap.hpp"

// ── Abgeleitete Klasse: FragTrap ──────────────────────────────────────────
class FragTrap : virtual public ClapTrap
{
	public:
	    // ===== Orthodox Canonical Form =====
	    FragTrap();                                 // Default constructor
	    explicit FragTrap(const std::string &name); // Named constructor
	    FragTrap(const FragTrap &other);            // Copy constructor
	    FragTrap& operator=(const FragTrap &other); // Copy assignment operator
	    ~FragTrap();                                // Destructor
	
	    // ===== Aktionen =====
	    void attack(const std::string &target); // überschreibt ClapTrap::attack
	    void highFivesGuys();                   // spezielle Fähigkeit
};

#endif
