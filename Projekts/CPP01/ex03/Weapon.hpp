/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Weapon.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 11:36:16 by reriebsc          #+#    #+#             */
/*   Updated: 2025/08/24 11:39:54 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef WEAPON_HPP
# define WEAPON_HPP

#include <string>

class Weapon
{
	private:
		std::string _type;
		
	public:
		// Constructors
		Weapon();
		Weapon(std::string type);
		~Weapon();
		
		// Member functions
		void setType(std::string type);
		const std::string &getType() const;
};

#endif
