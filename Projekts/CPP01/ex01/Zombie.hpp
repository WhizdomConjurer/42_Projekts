/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Zombie.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 09:53:42 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/06 14:09:51 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ZOMBIE_HPP
# define ZOMBIE_HPP

# include <string>
# include <iostream>

// --- ANSI Colors (ok für 42) ---
# define C_RESET   "\x1b[0m"
# define C_BOLD    "\x1b[1m"
# define C_YELLOW  "\x1b[33m"
# define C_CYAN    "\x1b[36m"
# define C_GREEN   "\x1b[32m"
# define C_RED     "\x1b[31m"

//class Zombie 
//{
//private:
//    std::string _name;
//
//public:
//    Zombie();                        
//    explicit Zombie(std::string name);
//    ~Zombie();
//
//    void setName(const std::string& n);
//    void announce() const;           
//};


class Zombie
{
	private:
	    std::string _name;

	public:
	    Zombie();
	    explicit Zombie(const std::string& name); 
	    ~Zombie();

	    void setName(const std::string& n);  
	    void announce() const;                 
};
	
	Zombie* zombieHorde(int N, std::string name);

#endif
