/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Conversion.hpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yzhang2 <yzhang2@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/14 14:16:36 by yzhang2           #+#    #+#             */
/*   Updated: 2026/05/14 14:46:19 by yzhang2          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#ifndef CONVERSION_HPP
#define CONVERSION_HPP

#include <string>

enum LiteralType
{
	TYPE_INVALID,
	TYPE_CHAR,
	TYPE_INT,
	TYPE_FLOAT,
	TYPE_DOUBLE,
	TYPE_SPECIAL
};

struct Literal
{
	LiteralType type;
	double value;
	bool valid;
};

LiteralType findLiteralType(const std::string &input);
Literal parseLiteral(const std::string &input);
void printChar(const Literal &literal);
void printInt(const Literal &literal);
void printFloat(const Literal &literal);
void printDouble(const Literal &literal);

#endif
