/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Harl.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 15:55:58 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/06 16:31:44 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Harl.hpp"

// --- ctor/dtor ---
Harl::Harl() {}
Harl::~Harl() {}

void Harl::_printHeader(const std::string &tag, const char* color)
{
    std::cout << C_BOLD << color << "[ " << tag << " ]" << C_RESET << std::endl;
}

void Harl::_debug(void)
{
    std::cout << C_DIM
              << "I love having extra bacon for my 7XL-double-cheese-triple-pickle-"
                 "specialketchup burger. I really do!"
              << C_RESET << std::endl;
}

void Harl::_info(void)
{
    std::cout << C_DIM
              << "I cannot believe adding extra bacon costs more money. You didn't put "
                 "enough bacon in my burger! If you did, I wouldn't be asking for more!"
              << C_RESET << std::endl;
}

void Harl::_warning(void)
{
    std::cout << C_DIM
              << "I think I deserve to have some extra bacon for free. I've been coming "
                 "for years whereas you started working here since last month."
              << C_RESET << std::endl;
}

void Harl::_error(void)
{
    std::cout << C_DIM
              << "This is unacceptable! I want to speak to the manager now."
              << C_RESET << std::endl;
}

void Harl::complain(const std::string &level)
{
    const std::string levels[4] = { "DEBUG", "INFO", "WARNING", "ERROR" };
    const char* COLORS[4]       = { C_CYAN,  C_GREEN, C_YELLOW, C_RED   };

    typedef void (Harl::*Fn)();
    Fn fns[4] = { &Harl::_debug, &Harl::_info, &Harl::_warning, &Harl::_error };

    int idx = -1;
    for (int k = 0; k < 4; ++k)
        if (levels[k] == level) { idx = k; break; }

    if (idx == -1) {
        std::cout << C_BOLD << C_MAGENTA
                  << "[ Probably complaining about insignificant problems ]"
                  << C_RESET << std::endl;
        return;
    }
    for (int j = idx; j < 4; ++j) {
        _printHeader(levels[j], COLORS[j]);
        (this->*fns[j])();
    }
}

