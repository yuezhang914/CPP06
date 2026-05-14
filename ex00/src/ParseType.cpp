/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ParseType.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yzhang2 <yzhang2@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/14 14:17:07 by yzhang2           #+#    #+#             */
/*   Updated: 2026/05/14 14:46:37 by yzhang2          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Conversion.hpp"
#include <cctype>

static bool isSpecialLiteral(const std::string &input)
{
	return (input == "nan" || input == "nanf" || input == "+inf" || input == "-inf" || input == "+inff" || input == "-inff");
}

static bool isCharLiteral(const std::string &input)
{
	if (input.length() == 1 && !std::isdigit(static_cast<unsigned char>(input[0])))
		return (true);
	return (input.length() == 3 && input[0] == '\'' && input[2] == '\'');
}

static bool isIntLiteral(const std::string &input)
{
	std::size_t index;

	index = 0;
	if (input[index] == '+' || input[index] == '-')
		index++;
	if (index == input.length())
		return (false);
	while (index < input.length())
	{
		if (!std::isdigit(static_cast<unsigned char>(input[index])))
			return (false);
		index++;
	}
	return (true);
}

static bool isDecimalLiteral(const std::string &input, bool hasSuffix)
{
	std::size_t index;
	std::size_t end;
	bool before;
	bool after;

	index = 0;
	end = input.length();
	before = false;
	after = false;
	if (end == 0 || (hasSuffix && (end < 2 || input[end - 1] != 'f')))
		return (false);
	if (hasSuffix)
		end--;
	if (input[index] == '+' || input[index] == '-')
		index++;
	while (index < end && std::isdigit(static_cast<unsigned char>(input[index])))
	{
		before = true;
		index++;
	}
	if (index >= end || input[index] != '.')
		return (false);
	index++;
	while (index < end && std::isdigit(static_cast<unsigned char>(input[index])))
	{
		after = true;
		index++;
	}
	return (index == end && before && after);
}

LiteralType findLiteralType(const std::string &input)
{
	if (input.empty())
		return (TYPE_INVALID);
	if (isSpecialLiteral(input))
		return (TYPE_SPECIAL);
	if (isCharLiteral(input))
		return (TYPE_CHAR);
	if (isIntLiteral(input))
		return (TYPE_INT);
	if (isDecimalLiteral(input, true))
		return (TYPE_FLOAT);
	if (isDecimalLiteral(input, false))
		return (TYPE_DOUBLE);
	return (TYPE_INVALID);
}
