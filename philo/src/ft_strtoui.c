/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   ft_strtoui.c                                       :+:    :+:            */
/*                                                     +:+                    */
/*   By: mnijsen <mnijsen@student.42.fr>              +#+                     */
/*                                                   +#+                      */
/*   Created: 2023/10/03 15:14:59 by mnijsen       #+#    #+#                 */
/*   Updated: 2024/03/27 13:20:39 by mnijsen       ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	isnums(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (!((str[i] >= '0' && str[i] <= '9') || \
			(str[i] >= 9 && str[i] <= 13) || str[i] == 32))
			return (0);
		i++;
	}
	return (1);
}

/*
returns -1 incase of a number larger then intmax or if it contains anything but
spaces infront of the given number
*/
int	ft_strtoui(char *nptr, unsigned int *input)
{
	size_t	i;

	i = 0;
	*input = 0;
	if (!isnums(nptr))
		return (-1);
	while ((nptr[i] >= 9 && nptr[i] <= 13) || nptr[i] == 32)
		i++;
	while ((nptr[i] >= '0' && nptr[i] <= '9'))
	{
		if (nptr[i] - 48 + *input * 10 < *input)
			return (-1);
		*input = nptr[i] - 48 + *input * 10;
		i++;
	}
	return (0);
}
