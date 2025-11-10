/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Fixed.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 19:39:49 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/06 21:34:12 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FIXED_HPP
# define FIXED_HPP

# include <iostream>
# include <cmath>   // roundf

// Farben (optional)
# define C_RESET   "\x1b[0m"
# define C_BOLD    "\x1b[1m"
# define C_RED     "\x1b[31m"
# define C_GREEN   "\x1b[32m"
# define C_YELLOW  "\x1b[33m"
# define C_BLUE    "\x1b[34m"
# define C_MAGENTA "\x1b[35m"
# define C_CYAN    "\x1b[36m"

class Fixed
{
private:
    int                 _value;                      // fixed-point Rohwert
    static const int    _fractionalBits = 8;         // Anzahl Nachkommabits

public:
    // Orthodox Canonical Form
    Fixed();                                         // Default constructor
    Fixed(const Fixed &other);                       // Copy constructor
    Fixed& operator=(const Fixed &other);            // Copy assignment
    ~Fixed();                                        // Destructor

    // ex01: zusätzliche Konstruktoren
    explicit Fixed(const int n);                     // Int-Konstruktor
    explicit Fixed(const float f);                   // Float-Konstruktor

    // Konvertierungen
    float toFloat(void) const;                       // Fixed -> float
    int   toInt(void)   const;                       // Fixed -> int

    // ex00-API
    int  getRawBits(void) const;
    void setRawBits(int const raw);

    // (optional) Zugriff auf fractionalBits für Tests/Debug
    static int fractionalBits() { return _fractionalBits; }

    // ========= ex02: Operator-Overloads =========

    // Vergleichsoperatoren
    bool operator> (const Fixed &rhs) const;
    bool operator< (const Fixed &rhs) const;
    bool operator>=(const Fixed &rhs) const;
    bool operator<=(const Fixed &rhs) const;
    bool operator==(const Fixed &rhs) const;
    bool operator!=(const Fixed &rhs) const;

    // Arithmetische Operatoren
    Fixed operator+(const Fixed &rhs) const;
    Fixed operator-(const Fixed &rhs) const;
    Fixed operator*(const Fixed &rhs) const;
    Fixed operator/(const Fixed &rhs) const;

    // Inkrement/Dekrement
    // pre
    Fixed& operator++();   // ++a  : erhöhe um kleinste darstellbare Einheit (ε)
    Fixed& operator--();   // --a
    // post
    Fixed  operator++(int); // a++  : Dummy-Int-Param unterscheidet post von pre
    Fixed  operator--(int); // a--

    // min / max (statisch), je eine non-const- und const-Variante
    static Fixed&       min(Fixed &a, Fixed &b);
    static const Fixed& min(const Fixed &a, const Fixed &b);
    static Fixed&       max(Fixed &a, Fixed &b);
    static const Fixed& max(const Fixed &a, const Fixed &b);
};

// Ausgabeoperator <<  (Fixed wird als float dargestellt)
std::ostream& operator<<(std::ostream& os, const Fixed& fx);

#endif


