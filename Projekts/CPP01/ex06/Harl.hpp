/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Harl.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 15:51:30 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/06 16:31:52 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HARL_HPP
# define HARL_HPP

# include <iostream>
# include <string>

/// ---------- Colors ----------
# define C_RESET   "\x1b[0m"
# define C_BOLD    "\x1b[1m"
# define C_DIM     "\x1b[2m"

# define C_RED     "\x1b[31m"
# define C_GREEN   "\x1b[32m"
# define C_YELLOW  "\x1b[33m"
# define C_BLUE    "\x1b[34m"
# define C_MAGENTA "\x1b[35m"
# define C_CYAN    "\x1b[36m"

class Harl
{
	private:
		void _debug(void);
		void _info(void);
		void _warning(void);
		void _error(void);

		// Hilfsfunktion: farbigen Header drucken
		static void _printHeader(const std::string &tag, const char* color);

	public:
		Harl();
		~Harl();
		// filtert und gibt ab level alles aus
		void complain(const std::string &level);
};

#endif
