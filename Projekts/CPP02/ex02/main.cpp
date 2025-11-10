/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 19:40:54 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/06 21:34:10 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "Fixed.hpp"

#include "Fixed.hpp"

int main(void)
{
	{
		std::cout << C_YELLOW << "From PDF\n" << C_RESET;

		Fixed a;
		Fixed const b( Fixed(5.05f) * Fixed(2) );

		std::cout << C_CYAN << "a            = " << C_RESET << a   << std::endl;
		std::cout << C_CYAN << "++a          = " << C_RESET << ++a << std::endl;
		std::cout << C_CYAN << "a            = " << C_RESET << a   << std::endl;
		std::cout << C_CYAN << "a++          = " << C_RESET << a++ << std::endl;
		std::cout << C_CYAN << "a (after++)  = " << C_RESET << a   << std::endl;

		std::cout << C_GREEN << "b            = " << C_RESET << b  << std::endl;

		std::cout << C_MAGENTA << "max(a, b)    = " << C_RESET << Fixed::max(a, b) << std::endl;
	}

	std::cout << std::endl;

	{
		std::cout << C_YELLOW << "Additional Tests\n" << C_RESET;

		Fixed       a;
		Fixed       b( Fixed(5.05f) * Fixed(2) );
		Fixed const c( Fixed(5.05f) / Fixed(2) );
		Fixed const d( Fixed(5.05f) + Fixed(2) );
		Fixed const e( Fixed(5.05f) - Fixed(2) );

		std::cout << C_GREEN  << "initial value b " << C_RESET << b << std::endl;
		std::cout << C_GREEN  << "initial value c " << C_RESET << c << std::endl;
		std::cout << C_GREEN  << "initial value d " << C_RESET << d << std::endl;
		std::cout << C_GREEN  << "initial value e " << C_RESET << e << std::endl;
		std::cout << C_GREEN  << "initial value a " << C_RESET << a << std::endl;

		// Vergleiche nur Fixed<->Fixed (typsicher)
		std::cout << "\n" << C_BLUE << "is " << b << " > " << a << "? "  << C_RESET << (b > a) << " (true)"                  << std::endl;
		std::cout <<         C_BLUE << "is " << b << " < " << a << "? "  << C_RESET << (b < a) << " (false)"                 << std::endl;
		std::cout <<         C_BLUE << "is " << a << " == 0? "           << C_RESET << (a == Fixed(0)) << " (true)"          << std::endl;
		std::cout <<         C_BLUE << "is " << a << " != 42? "          << C_RESET << (a != Fixed(42)) << " (true)"         << std::endl;
		std::cout <<         C_BLUE << "is " << e << " >= " << d << "? " << C_RESET << (e >= d) << " (false)"                << std::endl;
		std::cout <<         C_BLUE << "is " << e << " <= 3.04688? "     << C_RESET << (e <= Fixed(3.04688f)) << " (true)\n" << std::endl;

		std::cout << C_CYAN << "initial value a " << C_RESET << a                                              << std::endl;
		std::cout << C_CYAN << "a++            "  << C_RESET << a++                                            << std::endl;
		std::cout << C_CYAN << "a (after++)    "  << C_RESET << a << "  " << C_YELLOW << "(+1/256)" << C_RESET << std::endl;
		std::cout << C_CYAN << "++a            "  << C_RESET << ++a                                            << std::endl;
		std::cout << C_CYAN << "a (after ++a)  "  << C_RESET << a << "  " << C_YELLOW << "(+1/256)" << C_RESET << std::endl;

		std::cout << "\n" <<   C_MAGENTA << "initial value b " << C_RESET << b                                              << std::endl;
		std::cout <<           C_MAGENTA << "b--            "  << C_RESET << b--                                            << std::endl;
		std::cout <<           C_MAGENTA << "b (after--)    "  << C_RESET << b << "  " << C_YELLOW << "(-1/256)" << C_RESET << std::endl;
		std::cout <<           C_MAGENTA << "--b            "  << C_RESET << --b                                            << std::endl;
		std::cout <<           C_MAGENTA << "b (after --b)  "  << C_RESET << b << "  " << C_YELLOW << "(-1/256)" << C_RESET << std::endl;

		std::cout << "\n" << C_RED << "min(" << d << ", " << e << ")     = " << C_RESET << Fixed::min(const_cast<Fixed&>(d), const_cast<Fixed&>(e)) << std::endl;
		std::cout <<         C_RED << "max(" << e << ", " << a << ")     = " << C_RESET << Fixed::max(const_cast<Fixed&>(e), a)                     << std::endl;

		// konstante Variante demonstrieren
		std::cout <<        C_RED << "const max(" << d << ", " << c << ") = " << C_RESET << Fixed::max(d, c) << std::endl;
		std::cout <<        C_RED << "const min(" << d << ", " << c << ") = " << C_RESET << Fixed::min(d, c) << std::endl;
	}

	return 0;
}

