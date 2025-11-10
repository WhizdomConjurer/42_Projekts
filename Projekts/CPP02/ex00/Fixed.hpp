/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Fixed.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 19:39:49 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/06 20:44:48 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FIXED_HPP
# define FIXED_HPP

# include <iostream>

// Farben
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
	    int                 _value;
	    static const int    _fractionalBits = 8;
	
	public:
	    // Orthodox Canonical Form
	    Fixed();                         // Default constructor
	    Fixed(const Fixed &other);       // Copy constructor
	    Fixed& operator=(const Fixed &other); // Copy assignment operator
	    ~Fixed();                        // Destructor
	
	    // Member functions
	    int  getRawBits(void) const;
	    void setRawBits(int const raw);
};

#endif
