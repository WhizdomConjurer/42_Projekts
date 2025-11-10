/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Harl.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 12:07:34 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/06 15:48:25 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Harl.hpp"

Harl::Harl() {}
Harl::~Harl() {}

void Harl::_debug(void) 
{
    std::cout
        << C_CYAN << "[DEBUG] " << C_RESET
        << "I love having extra bacon for my 7XL-double-cheese-triple-pickle-"
           "special-ketchup burger. I really do!"
        << std::endl;
}

void Harl::_info(void) 
{
    std::cout
        << C_BLUE << "[INFO] " << C_RESET
        << "I cannot believe adding extra bacon costs more money. You didn't put "
           "enough bacon in my burger! If you did, I wouldn't be asking for more!"
        << std::endl;
}

void Harl::_warning(void) 
{
    std::cout
        << C_YELLOW << "[WARNING] " << C_RESET
        << "I think I deserve to have some extra bacon for free. I've been coming "
           "for years whereas you started working here since last month."
        << std::endl;
}

void Harl::_error(void) 
{
    std::cout
        << C_RED << "[ERROR] " << C_RESET
        << "This is unacceptable! I want to speak to the manager now."
        << std::endl;
}

void Harl::complain(const std::string &level) 
{
    // Pointer-to-member setup
    typedef void (Harl::*FuncPtr)(void);
    const std::string levels[4] = { "DEBUG", "INFO", "WARNING", "ERROR" };
    const FuncPtr fptr[4] = { &Harl::_debug, &Harl::_info, &Harl::_warning, &Harl::_error };

    for (int i = 0; i < 4; ++i) {
        if (levels[i] == level) {
            (this->*fptr[i])();
            return;
        }
    }
    std::cout << C_DIM << "[…] " << C_RESET << "No valid level." << std::endl;
}
