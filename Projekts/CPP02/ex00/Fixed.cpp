/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Fixed.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 19:40:32 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/06 20:44:52 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Fixed.hpp"

// Default constructor
Fixed::Fixed() : _value(0)
{
    std::cout << C_GREEN << "[Default constructor called]" << C_RESET << std::endl;
}

// Copy constructor
Fixed::Fixed(const Fixed &other)
{
    std::cout << C_CYAN << "[Copy constructor called]" << C_RESET << std::endl;
    *this = other; // reuse assignment logic
}

// Copy assignment operator
Fixed& Fixed::operator=(const Fixed &other)
{
    std::cout << C_YELLOW << "[Copy assignment operator called]" << C_RESET << std::endl;
    if (this != &other)
        this->_value = other.getRawBits();
    return *this;
}

// Destructor
Fixed::~Fixed()
{
    std::cout << C_RED << "[Destructor called]" << C_RESET << std::endl;
}

// Getter
int Fixed::getRawBits(void) const
{
    std::cout << C_BLUE << "[getRawBits member function called]" << C_RESET << std::endl;
    return this->_value;
}

// Setter
void Fixed::setRawBits(int const raw)
{
    std::cout << C_MAGENTA << "[setRawBits member function called]" << C_RESET << std::endl;
    this->_value = raw;
}

