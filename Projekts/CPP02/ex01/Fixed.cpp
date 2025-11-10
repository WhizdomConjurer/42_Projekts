/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Fixed.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 19:40:32 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/06 21:04:53 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Fixed.hpp"

Fixed::Fixed() : _value(0)
{
    std::cout << C_CYAN << "Default constructor called" << C_RESET << std::endl;
}

Fixed::Fixed(const Fixed &other) : _value(other._value)
{
    std::cout << C_BLUE << "Copy constructor called" << C_RESET << std::endl;
}

Fixed& Fixed::operator=(const Fixed &other)
{
    std::cout << C_MAGENTA << "Copy assignment operator called" << C_RESET << std::endl;
    if (this != &other)
        this->_value = other._value;
    return *this;
}

Fixed::~Fixed()
{
    std::cout << C_RED << "Destructor called" << C_RESET << std::endl;
}

// --------- NEU: Konstruktoren für ex01 ---------

Fixed::Fixed(const int n)
{
    std::cout << C_GREEN << "Int constructor called" << C_RESET << std::endl;
    // Beispiel: 10 -> 10 << 8  == 2560  (Skalierung um 2^8)
    this->_value = (n << _fractionalBits);
}

Fixed::Fixed(const float f)
{
    std::cout << C_YELLOW << "Float constructor called" << C_RESET << std::endl;
    // f * 2^8 runden und als int speichern
    const float scaled = f * static_cast<float>(1 << _fractionalBits);
    this->_value = static_cast<int>(roundf(scaled));
}

// --------- Konvertierungen ---------

float Fixed::toFloat(void) const
{
    return static_cast<float>(this->_value) / static_cast<float>(1 << _fractionalBits);
}

int Fixed::toInt(void) const
{
    // Durch Rechts-Shift wird der Nachkommaanteil abgeschnitten (Floor Richtung 0 bei positiven Werten)
    return (this->_value >> _fractionalBits);
}

// --------- ex00-API ---------

int Fixed::getRawBits(void) const
{
    // (Hinweis: In ex00 sollte hier eine Logzeile sein. Für ex01 lassen viele Korrekturen sie weg.)
    return this->_value;
}

void Fixed::setRawBits(int const raw)
{
    this->_value = raw;
}

// --------- Operator<< ---------

std::ostream& operator<<(std::ostream& os, const Fixed& fx)
{
    os << fx.toFloat();
    return os;
}


