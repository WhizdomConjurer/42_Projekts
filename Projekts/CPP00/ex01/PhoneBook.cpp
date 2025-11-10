/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PhoneBook.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/23 11:25:59 by reriebsc          #+#    #+#             */
/*   Updated: 2025/08/23 13:45:56 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PhoneBook.hpp"

// other functions
int search_oldest_entry(Contact contacts[MAX_CONTACTS])
{
	int oldest;
	oldest = 0;


	for(int i = 0; i < MAX_CONTACTS; i++)
	{
		if(contacts[i].getCreated() < contacts[oldest].getCreated())
			oldest = i;
	}
	return (oldest);
}

//#########################################
// Constructors
//#########################################
PhoneBook::PhoneBook()
{
	contacts_nbr = 0;
}

PhoneBook::~PhoneBook()
{
	
}

//#########################################
// Member functions
//#########################################
void PhoneBook::addContact(std::string first_name, 
		std::string last_name, 
		std::string nick_name,
		std::string phone_number, 
		std::string darkest_secret)
{
	if(contacts_nbr < MAX_CONTACTS)
	{
		contacts[contacts_nbr] = Contact(first_name,
			last_name, 
			nick_name, 
			phone_number, 
			darkest_secret);
		contacts_nbr++;
	}
	else
		contacts[search_oldest_entry(contacts)] = Contact(first_name, 
			last_name, 
			nick_name, 
			phone_number, 
			darkest_secret);
}

int PhoneBook::getNumEntries()
{
	return (contacts_nbr);
}
