/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 12:11:43 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/08 16:08:58 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ClapTrap.hpp"
#include "ScavTrap.hpp"
#include "FragTrap.hpp"
#include "DiamondTrap.hpp"

int main()
{
    std::cout << C_BOLD << C_YELLOW
              << "\n===== Construct Phase ====="
              << C_RESET << std::endl;

    ClapTrap    a("Robot");
    ScavTrap    s("Scav");
    FragTrap    f("Fraggy");
    DiamondTrap d("Dia");

    std::cout << C_BOLD << C_YELLOW
              << "\n===== ClapTrap Actions ====="
              << C_RESET << std::endl;

    a.attack("Mech");
    a.takeDamage(4);
    a.beRepaired(4);
    a.takeDamage(11);
    a.attack("Mech"); // keine Energie/kein HP -> sollte blocken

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
              << "\n===== DiamondTrap Actions ====="
              << C_RESET << std::endl;

    d.whoAmI();                // zeigt DiamondTrap-Name + ClapTrap-Name
    d.attack("TargetX");       // kommt von ScavTrap (per using)
    d.guardGate();             // geerbt von ScavTrap
    d.highFivesGuys();         // geerbt von FragTrap
    d.takeDamage(42);
    d.beRepaired(10);
    d.attack("TargetY");

    std::cout << C_BOLD << C_YELLOW
              << "\n===== DiamondTrap Copy & Assignment ====="
              << C_RESET << std::endl;

    DiamondTrap d2(d);   // Copy-Konstruktor
    d2.whoAmI();

    DiamondTrap d3;      // Default + Zuweisung
    d3 = d;
    d3.whoAmI();

    std::cout << C_BOLD << C_YELLOW
              << "\n===== Destruct Phase ====="
              << C_RESET << std::endl;

    return 0;
}


