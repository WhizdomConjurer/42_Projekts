/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zombieHorde.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 10:04:32 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/06 14:03:10 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Zombie.hpp"

Zombie	*zombieHorde(int x, std::string name)
{
	Zombie	*zombieHorde;

	zombieHorde = new Zombie[x];
	for (int i = 0; i < x; i++)
	{
		zombieHorde[i] = Zombie(name);
	}
	return (zombieHorde);
}

//Zombie* zombieHorde(int n, std::string name) 
//{
//    if (n <= 0) 
//		return 0;
//		                
//    Zombie* horde = new Zombie[n];       
//    for (int i = 0; i < n; ++i) 
//	{
//        horde[i].setName(name);          
//    }
//    return horde;
//}
