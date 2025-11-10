/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/23 10:54:16 by reriebsc          #+#    #+#             */
/*   Updated: 2025/08/23 13:45:50 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Contact.hpp"
#include "PhoneBook.hpp"
#include "main.hpp"
#include "colors.hpp"


std::string ft_getUserInput(const std::string &message)
{
    std::string user_input;

    while (user_input.empty())
    {
        std::cout << C_YELLOW << C_BOLD << message << C_RESET;
        if (!std::getline(std::cin, user_input))
        {
            std::cout << C_RED << "Input aborted." << C_RESET << std::endl;
            return "";
        }
        if (user_input.empty())
        {
            std::cout << C_RED << "⚠ Field cannot be empty!" << C_RESET << std::endl;
        }
    }
    return user_input;
}

void ft_contact_add(PhoneBook *phonebook)
{
    std::cout << C_CYAN << C_BOLD
              << "\n--- Add a New Contact ---"
              << C_RESET << std::endl;

    std::string first_name     = ft_getUserInput("➤ First Name: ");
    std::string last_name      = ft_getUserInput("➤ Last Name: ");
    std::string nick_name      = ft_getUserInput("➤ Nickname: ");
    std::string phone_number   = ft_getUserInput("➤ Phone Number: ");
    std::string darkest_secret = ft_getUserInput("➤ Darkest Secret: ");
	
	phonebook->addContact(first_name,
							last_name,
							nick_name,
							phone_number,
							darkest_secret);
}

int main(void)
{
	std::string command;
	PhoneBook phoneBook;

	std::cout << C_CYAN << C_BOLD
              << "📒 PHONEBOOK — type ADD, SEARCH or EXIT"
              << C_RESET << std::endl;
	
	while (1)
	{
		std::cout << "Type ADD to save a new contact, SEARCH to search for a contact or EXIT to exit the program" << std::endl;
		std::cout << "Enter command: ";
		if (!(std::getline(std::cin, command)))
			return 1;
		if (command == "ADD")
		{
			std::cout << C_GREEN << "→ Adding a new contact…" << C_RESET << std::endl;
			ft_contact_add(&phoneBook);
		}
		else if (command == "SEARCH")
		{
			std::cout << C_BLUE << "→ Search mode" << C_RESET << std::endl;
			search_contact(&phoneBook);
		}
		else if (command == "EXIT")
		{
			std::cout << C_DIM << "Bye!" << C_RESET << std::endl;
			break;
		}
		else
			std::cout << C_RED << "⚠ Invalid Command!." << C_RESET << std::endl;
	}
	return 0;
}
