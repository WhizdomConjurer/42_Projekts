/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   HumanB.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 11:43:52 by reriebsc          #+#    #+#             */
/*   Updated: 2025/08/24 11:49:55 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HUMANB_HPP
# define HUMANB_HPP

# define C_RESET   "\x1b[0m"
# define C_BOLD    "\x1b[1m"
# define C_DIM     "\x1b[2m"
# define C_UL      "\x1b[4m"

# define C_BLACK   "\x1b[30m"
# define C_RED     "\x1b[31m"
# define C_GREEN   "\x1b[32m"
# define C_YELLOW  "\x1b[33m"
# define C_BLUE    "\x1b[34m"
# define C_MAGENTA "\x1b[35m"
# define C_CYAN    "\x1b[36m"
# define C_WHITE   "\x1b[37m"

# define BG_RED    "\x1b[41m"
# define BG_GREEN  "\x1b[42m"
# define BG_YELLOW "\x1b[43m"
# define BG_BLUE   "\x1b[44m"

#include "Weapon.hpp"
#include <string>
#include <iostream>

class HumanB
{
	private:
		std::string _name;
		Weapon *_weapon;
	public:
		// Constructors
		HumanB(std::string name);
		~HumanB();

		// Member functions
		void attack();
		void setWeapon(Weapon &weapon);
};

#endif
