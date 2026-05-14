/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yzhang2 <yzhang2@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/14 14:52:45 by yzhang2           #+#    #+#             */
/*   Updated: 2026/05/14 16:46:59 by yzhang2          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Base.hpp"
#include <cstdlib>
#include <ctime>

int main(void)
{
	Base *ptr;
	int count;

	std::srand(static_cast<unsigned int>(std::time(NULL)));
	count = 0;
	while (count < 5)
	{
		ptr = generate();
		identify(ptr);
		identify(*ptr);
		delete ptr;
		count++;
	}
	return (0);
}
