/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Parse.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yzhang2 <yzhang2@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/14 14:17:00 by yzhang2           #+#    #+#             */
/*   Updated: 2026/05/14 14:46:35 by yzhang2          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Conversion.hpp"
#include <cstdlib>
#include <cerrno>

static void initLiteral(Literal &literal)
{
	literal.type = TYPE_INVALID;
	literal.value = 0.0;
	literal.valid = false;
}

Literal parseLiteral(const std::string &input)
{
	Literal literal;
	char *end;

	initLiteral(literal);
	literal.type = findLiteralType(input);
	if (literal.type == TYPE_INVALID)
		return (literal);
	literal.valid = true;
	if (literal.type == TYPE_CHAR)
	{
		if (input.length() == 1)
			literal.value = static_cast<unsigned char>(input[0]);
		else
			literal.value = static_cast<unsigned char>(input[1]);
		return (literal);
	}
	errno = 0;
	literal.value = std::strtod(input.c_str(), &end);
	(void)end;
	if (errno == ERANGE)
		literal.valid = false;
	return (literal);
}
