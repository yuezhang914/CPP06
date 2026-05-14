/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Print.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yzhang2 <yzhang2@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/14 14:17:17 by yzhang2           #+#    #+#             */
/*   Updated: 2026/05/14 14:46:41 by yzhang2          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Conversion.hpp"
#include <iostream>
#include <iomanip>
#include <limits>
#include <cmath>
#include <cctype>

void printChar(const Literal &literal)
{
	int value;

	if (!literal.valid || literal.value != literal.value || literal.value < 0 || literal.value > 127)
	{
		std::cout << "char: impossible" << std::endl;
		return;
	}
	value = static_cast<int>(literal.value);
	if (!std::isprint(value))
		std::cout << "char: Non displayable" << std::endl;
	else
		std::cout << "char: '" << static_cast<char>(value) << "'" << std::endl;
}

void printInt(const Literal &literal)
{
	int value;
	double max;
	double min;

	max = static_cast<double>(std::numeric_limits<int>::max());
	min = static_cast<double>(std::numeric_limits<int>::min());
	if (!literal.valid || literal.value != literal.value || literal.value < min || literal.value > max)
	{
		std::cout << "int: impossible" << std::endl;
		return;
	}
	value = static_cast<int>(literal.value);
	std::cout << "int: " << value << std::endl;
}

/*
Save the old std::cout format, temporarily print value with fixed and precision 1, then restore the old format so later output is not affected.
oldFlags is a std::ios::fmtflags value that saves std::cout's old display mode.
oldPrecision is a std::streamsize value that saves std::cout's old precision setting.
*/
static void printOneDecimal(double value)
{
	std::ios::fmtflags oldFlags;
	std::streamsize oldPrecision;

	oldFlags = std::cout.flags();
	oldPrecision = std::cout.precision();
	std::cout << std::fixed << std::setprecision(1) << value;
	std::cout.flags(oldFlags);
	std::cout.precision(oldPrecision);
}

void printFloat(const Literal &literal)
{
	float value;
	double limit;

	limit = static_cast<double>(std::numeric_limits<float>::max());
	if (!literal.valid)
		std::cout << "float: impossible" << std::endl;
	else if (literal.value != literal.value)
		std::cout << "float: nanf" << std::endl;
	else if (literal.value == std::numeric_limits<double>::infinity())
		std::cout << "float: +inff" << std::endl;
	else if (literal.value == -std::numeric_limits<double>::infinity())
		std::cout << "float: -inff" << std::endl;
	else if (literal.value > limit || literal.value < -limit)
		std::cout << "float: impossible" << std::endl;
	else
	{
		value = static_cast<float>(literal.value);
		std::cout << "float: ";
		if (std::floor(static_cast<double>(value)) == static_cast<double>(value))
			printOneDecimal(static_cast<double>(value));
		else
			std::cout << value;
		std::cout << "f" << std::endl;
	}
}

void printDouble(const Literal &literal)
{
	if (!literal.valid)
		std::cout << "double: impossible" << std::endl;
	else if (literal.value != literal.value)
		std::cout << "double: nan" << std::endl;
	else if (literal.value == std::numeric_limits<double>::infinity())
		std::cout << "double: +inf" << std::endl;
	else if (literal.value == -std::numeric_limits<double>::infinity())
		std::cout << "double: -inf" << std::endl;
	else
	{
		std::cout << "double: ";
		if (std::floor(literal.value) == literal.value)
			printOneDecimal(literal.value);
		else
			std::cout << literal.value;
		std::cout << std::endl;
	}
}
