/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yzhang2 <yzhang2@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/14 14:16:51 by yzhang2           #+#    #+#             */
/*   Updated: 2026/05/14 14:46:32 by yzhang2          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"
#include <iostream>
#include <string>

int main(int argc, char **argv)
{
	std::string input;

	if (argc != 2)
	{
		std::cout << "Error: one argument is required" << std::endl;
		return (1);
	}
	input = argv[1];
	ScalarConverter::convert(input);
	return (0);
}

