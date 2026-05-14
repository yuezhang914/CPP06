/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yzhang2 <yzhang2@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/14 14:51:53 by yzhang2           #+#    #+#             */
/*   Updated: 2026/05/14 15:35:58 by yzhang2          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Serializer.hpp"
#include "Data.hpp"
#include <iostream>

int main(void)
{
	Data data;
	uintptr_t raw;
	Data *restored;

	data.value = 42;
	raw = Serializer::serialize(&data);
	restored = Serializer::deserialize(raw);
	std::cout << "original: " << &data << std::endl;
	std::cout << "raw: " << raw << std::endl;
	std::cout << "restored: " << restored << std::endl;
	if (restored == &data)
		std::cout << "equal: true" << std::endl;
	else
		std::cout << "equal: false" << std::endl;
	std::cout << "value before: " << restored->value << std::endl;
	restored->value = 100;
	std::cout << "value after: " << data.value << std::endl;
	return (0);
}
