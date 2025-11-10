/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 12:11:43 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/08 13:26:45 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ClapTrap.hpp"
#include "ScavTrap.hpp"

int main()
{
    std::cout << C_BOLD << C_YELLOW
              << "\n===== Construct Phase ====="
              << C_RESET << std::endl;

    ClapTrap a("Robot");
    ScavTrap s("Scav");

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
              << "\n===== Destruct Phase ====="
              << C_RESET << std::endl;

    return 0;
}

