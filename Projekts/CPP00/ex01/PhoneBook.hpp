/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PhoneBook.hpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/23 11:10:58 by reriebsc          #+#    #+#             */
/*   Updated: 2025/08/23 13:45:55 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHONEBOOK_HPP
# define PHONEBOOK_HPP
# include <iostream>
# include <string>
# include <iomanip>
# include <ctime>
# include "Contact.hpp"


# define MAX_CONTACTS 8

class PhoneBook
{
	private:
		int 	contacts_nbr;

	public:
		Contact contacts[MAX_CONTACTS];
		// Constructors
		PhoneBook();
		~PhoneBook();

		// Member functions
		void addContact(std::string first_name, 
						std::string last_name, 
						std::string nick_name,
						std::string phone_number, 
						std::string darkest_secret);
		int getNumEntries();
};

#endif
