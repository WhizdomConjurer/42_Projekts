/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 12:00:54 by reriebsc          #+#    #+#             */
/*   Updated: 2025/09/06 15:27:55 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <fstream>
#include <string>

static int open_files(const std::string &nameInputFile, const std::string &nameOutputfile,
                      std::ifstream &inputFile, std::ofstream &outputFile)
{
    inputFile.open(nameInputFile.c_str(), std::ios::in);
    outputFile.open(nameOutputfile.c_str(), std::ios::out | std::ios::trunc);

    if (!inputFile.is_open() || !outputFile.is_open())
    {
        std::cerr << "Failed to open files!" << std::endl;
        if (inputFile.is_open())  inputFile.close();
        if (outputFile.is_open()) outputFile.close();
        return 1;
    }
    return 0;
}

static std::string replace_all_in_line(const std::string &line,
                                       const std::string &to_find,
                                       const std::string &to_replace)
{
    if (to_find.empty() || to_find == to_replace)
        return line; // leer → vermeiden; identisch → nichts ändern

    std::string out;
    out.reserve(line.size());
    std::string::size_type pos = 0;
    while (true)
    {
        std::string::size_type hit = line.find(to_find, pos);
        if (hit == std::string::npos)
        {
            out.append(line, pos, std::string::npos);
            break;
        }
        out.append(line, pos, hit - pos);
        out.append(to_replace);
        pos = hit + to_find.size();
    }
    return out;
}

static void read_and_replace(char **argv, std::ifstream &inputFile, std::ofstream &outputFile)
{
    const std::string to_find    = argv[2];
    const std::string to_replace = argv[3];

    std::string line;
    while (std::getline(inputFile, line))
    {
        const std::string replaced_line = replace_all_in_line(line, to_find, to_replace);
        outputFile << replaced_line;

        // Nur dann eine neue Zeile schreiben, wenn noch Zeichen folgen
        // (bewahrt, ob die letzte Zeile im Original einen NL hatte oder nicht)
        if (inputFile.peek() != EOF)
            outputFile << '\n';
    }
}

int main(int argc, char **argv)
{
    if (argc != 4)
    {
        std::cerr << "Usage: " << (argc > 0 ? argv[0] : "sed_is_for_losers")
                  << " <filename> <s1> <s2>\n";
        return 1;
    }

    const std::string nameInputFile  = argv[1];
    const std::string nameOutputfile = nameInputFile + ".replace";
    const std::string s1 = argv[2];

    if (nameInputFile.empty())
    {
        std::cerr << "Error: filename must not be empty.\n";
        return 2;
    }
    if (s1.empty())
    {
        std::cerr << "Error: s1 must not be empty.\n";
        return 3;
    }

    std::ifstream inputFile;
    std::ofstream outputFile;
    if (open_files(nameInputFile, nameOutputfile, inputFile, outputFile))
        return 4;

    read_and_replace(argv, inputFile, outputFile);

    inputFile.close();
    outputFile.close();
    return 0;
}
