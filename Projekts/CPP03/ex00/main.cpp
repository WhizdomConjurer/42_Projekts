/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 12:11:43 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/08 12:11:49 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ClapTrap.hpp"

int main()
{
    ClapTrap a("WhizBot");

    a.attack("TargetOne");
    a.takeDamage(4);
    a.beRepaired(3);
    a.takeDamage(8);
    a.attack("TargetTwo");
    a.beRepaired(5);

    return 0;
}
