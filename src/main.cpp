/*
** EPITECH PROJECT, 2025
** main.cpp
** File description:
** _
*/

#include <iostream>
#include "../includes/Parser.hpp"

int main(void)
{
    Parser parser("config.cfg");
    parser.parse();
    std::cout << "Parsing completed successfully!" << std::endl;

    return 0;
}
