/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Fixed.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 19:40:32 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/06 21:34:13 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Fixed.hpp"

// ===== Canonical Form =====

Fixed::Fixed() : _value(0) {}

Fixed::Fixed(const Fixed &other) : _value(other._value) {}

Fixed& Fixed::operator=(const Fixed &other)
{
    if (this != &other)
        this->_value = other._value;
    return *this;
}

Fixed::~Fixed() {}

// ===== Konstruktoren (ex01) =====

Fixed::Fixed(const int n)
{
    _value = n << _fractionalBits;
}

Fixed::Fixed(const float f)
{
    // runden auf nächstgelegenen Rohwert
    _value = static_cast<int>(roundf(f * (1 << _fractionalBits)));
}

// ===== Konvertierungen =====

float Fixed::toFloat(void) const
{
    return static_cast<float>(_value) / static_cast<float>(1 << _fractionalBits);
}

int Fixed::toInt(void) const
{
    return _value >> _fractionalBits;
}

// ===== ex00-API =====

int Fixed::getRawBits(void) const
{
    return _value;
}

void Fixed::setRawBits(int const raw)
{
    _value = raw;
}

// ===== Vergleichsoperatoren (ex02) =====

bool Fixed::operator>(const Fixed &rhs) const  { return this->_value >  rhs._value; }
bool Fixed::operator<(const Fixed &rhs) const  { return this->_value <  rhs._value; }
bool Fixed::operator>=(const Fixed &rhs) const { return this->_value >= rhs._value; }
bool Fixed::operator<=(const Fixed &rhs) const { return this->_value <= rhs._value; }
bool Fixed::operator==(const Fixed &rhs) const { return this->_value == rhs._value; }
bool Fixed::operator!=(const Fixed &rhs) const { return this->_value != rhs._value; }

// ===== Arithmetische Operatoren (ex02) =====

Fixed Fixed::operator+(const Fixed &rhs) const
{
    Fixed out;
    out._value = this->_value + rhs._value;
    return out;
}

Fixed Fixed::operator-(const Fixed &rhs) const
{
    Fixed out;
    out._value = this->_value - rhs._value;
    return out;
}

Fixed Fixed::operator*(const Fixed &rhs) const
{
    Fixed out;
    // Zwischenergebnis in long, um Überlauf bei 32-bit int zu vermeiden
    long tmp   = static_cast<long>(this->_value) * static_cast<long>(rhs._value);
    out._value = static_cast<int>(tmp >> _fractionalBits);
    return out;
}

Fixed Fixed::operator/(const Fixed &rhs) const
{
    Fixed out;
    if (rhs._value == 0)
    {
        // Division durch 0: hier simpel behandeln (Undefined -> 0) oder Exception/Log
        // Für 42-Module reicht meist defensiv 0; optional: std::cerr << ...
        out._value = 0;
        return out;
    }
    long num   = (static_cast<long>(this->_value) << _fractionalBits);
    out._value = static_cast<int>(num / rhs._value);
    return out;
}

// ===== Inkrement/Dekrement (ex02) =====

// pre-increment: erst erhöhen, dann *this zurückgeben
Fixed& Fixed::operator++()
{
    ++_value; // +ε (1 Rohwert = 1 / (1<<fractionalBits))
    return *this;
}

// pre-decrement
Fixed& Fixed::operator--()
{
    --_value;
    return *this;
}

// post-increment: Kopie vorher zurückgeben, dann erhöhen
Fixed Fixed::operator++(int)
{
    Fixed tmp(*this);
    ++(*this);
    return tmp;
}

// post-decrement
Fixed Fixed::operator--(int)
{
    Fixed tmp(*this);
    --(*this);
    return tmp;
}

// ===== min / max (ex02) =====

Fixed& Fixed::min(Fixed &a, Fixed &b)
{
    return (a < b) ? a : b;
}

const Fixed& Fixed::min(const Fixed &a, const Fixed &b)
{
    return (a < b) ? a : b;
}

Fixed& Fixed::max(Fixed &a, Fixed &b)
{
    return (a > b) ? a : b;
}

const Fixed& Fixed::max(const Fixed &a, const Fixed &b)
{
    return (a > b) ? a : b;
}

// ===== Stream-Output =====

std::ostream& operator<<(std::ostream& os, const Fixed& fx)
{
    os << fx.toFloat();
    return os;
}



