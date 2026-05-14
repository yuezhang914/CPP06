/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yzhang2 <yzhang2@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/14 14:17:27 by yzhang2           #+#    #+#             */
/*   Updated: 2026/05/14 14:46:43 by yzhang2          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"
#include "Conversion.hpp"

void ScalarConverter::convert(const std::string &input)
{
	Literal literal;

	literal = parseLiteral(input);
	printChar(literal);
	printInt(literal);
	printFloat(literal);
	printDouble(literal);
}
