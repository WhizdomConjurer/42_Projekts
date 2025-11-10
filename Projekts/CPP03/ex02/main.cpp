/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 12:11:43 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/08 13:39:38 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ClapTrap.hpp"
#include "ScavTrap.hpp"
#include "FragTrap.hpp"

int main()
{
    std::cout << C_BOLD << C_YELLOW
              << "\n===== Construct Phase ====="
              << C_RESET << std::endl;

    ClapTrap a("Robot");
    ScavTrap s("Scav");
    FragTrap f("Fraggy");

    std::cout << C_BOLD << C_YELLOW
              << "\n===== ClapTrap Actions ====="
              << C_RESET << std::endl;

    a.attack("Mech");
    a.takeDamage(4);
    a.beRepaired(4);
    a.takeDamage(11);
    a.attack("Mech");

    std::cout << C_BOLD << C_YELLOW
              << "\n===== ScavTrap Actions ====="
              << C_RESET << std::endl;

    s.attack("Mech");
    s.takeDamage(50);
    s.beRepaired(20);
    s.guardGate();

    std::cout << C_BOLD << C_YELLOW
              << "\n===== FragTrap Actions ====="
              << C_RESET << std::endl;

    f.attack("Mech");
    f.takeDamage(30);
    f.beRepaired(15);
    f.highFivesGuys();

    std::cout << C_BOLD << C_YELLOW
              << "\n===== Copy & Assignment Tests ====="
              << C_RESET << std::endl;

    FragTrap f2(f);      // Copy constructor
    FragTrap f3;         
    f3 = f;              // Copy assignment

    std::cout << C_BOLD << C_YELLOW
              << "\n===== Destruct Phase ====="
              << C_RESET << std::endl;

    return 0;
}

