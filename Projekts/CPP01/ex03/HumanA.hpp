/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   HumanA.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 11:44:25 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/06 15:07:39 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HUMANA_HPP
# define HUMANA_HPP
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

class HumanA
{
	private:
		std::string _name;
		Weapon &_weapon;
	public:
		// Constructors
		HumanA(std::string name, Weapon &weapon);
		~HumanA();

		// Member functions
		void attack();
};

#endif
