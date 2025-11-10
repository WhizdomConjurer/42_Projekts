/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/23 12:54:03 by reriebsc          #+#    #+#             */
/*   Updated: 2025/08/23 13:45:58 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Contact.hpp"
#include "PhoneBook.hpp"
#include "main.hpp"
#include "colors.hpp"

static std::string format_field(const std::string &input, bool endline, const char* color = C_RESET)
{
    std::string out = input;

    if (out.size() > 10)
        out = out.substr(0, 9) + ".";

    std::cout << color << std::setw(10) << std::setfill(' ') << out << C_RESET;
    if (endline)
        std::cout << std::endl;
    else
        std::cout << "|";

    return out;
}

static void show_header()
{
    std::cout << C_BOLD << C_MAGENTA;
    format_field("index", false);
    format_field("first name", false);
    format_field("last name", false);
    format_field("nickname", true);
    std::cout << C_RESET;
}

static void show_entries(PhoneBook *book)
{
    for (int idx = 0; idx < book->getNumEntries(); ++idx)
    {
        std::cout << C_CYAN << std::setw(10) << std::setfill(' ') << (idx + 1) << C_RESET << "|";
        format_field(book->contacts[idx].getFirst_name(), false);
        format_field(book->contacts[idx].getLastName(), false);
        format_field(book->contacts[idx].getNick_name(), true);
    }
}

static void show_full_contact(const Contact &c)
{
    std::cout << C_GREEN << "\n--- Contact Details ---" << C_RESET << std::endl;
    std::cout << C_BOLD  << "First name:     "          << C_RESET << c.getFirst_name()     << std::endl;
    std::cout << C_BOLD  << "Last name:      "          << C_RESET << c.getLastName()       << std::endl;
    std::cout << C_BOLD  << "Nickname:       "          << C_RESET << c.getNick_name()      << std::endl;
    std::cout << C_BOLD  << "Phone number:   "          << C_RESET << c.getPhone_number()   << std::endl;
    std::cout << C_BOLD  << "Darkest secret: "          << C_RESET << c.getDarkest_secret() << std::endl;
}

void search_contact(PhoneBook *book)
{
    if (!book || book->getNumEntries() == 0)
    {
        std::cout << C_RED << "⚠ PhoneBook is empty." << C_RESET << std::endl;
        return;
    }

    show_header();
    show_entries(book);

    std::cout << C_YELLOW << "Select index: " << C_RESET;
    std::string choice;
    if (!(std::getline(std::cin, choice)))
    {
        std::cout << C_RED << "⚠ Invalid input." << C_RESET << std::endl;
    }
    else if (choice.empty() || !std::isdigit(choice.at(0)))
    {
        std::cout << C_RED << "⚠ Invalid input." << C_RESET << std::endl;
        return;
    }
    else
    {
        int choice_2 = std::atoi(choice.c_str());
        if (choice_2 >= 1 && choice_2 <= book->getNumEntries())
        {
            show_full_contact(book->contacts[choice_2 - 1]);
        }
        else
        {
            std::cout << C_RED << "⚠ Invalid index." << C_RESET << std::endl;
        }
    }
}
