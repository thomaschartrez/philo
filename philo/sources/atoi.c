/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   atoi.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tchartre <tchartre@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/12 09:02:00 by tchartre          #+#    #+#             */
/*   Updated: 2024/10/29 03:36:07 by tchartre         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

static int	check_overflow(long int temp, int signe)
{
	if (signe == -1)
	{
		if (-temp < -2147483648)
			return (-1);
	}
	else
	{
		if (temp > 2147483647)
			return (-1);
	}
	return (1);
}

int	ft_atoi(char *nptr)
{
	int			i;
	int			signe;
	long int	temp;

	signe = 1;
	i = 0;
	temp = 0;
	while (nptr[i] == ' ' || nptr[i] == '\t' || nptr[i] == '\n'
		|| nptr[i] == '\f' || nptr[i] == '\v' || nptr[i] == '\r')
		i++;
	if (nptr[i] == '-')
		signe = -1;
	if (nptr[i] == '-' || nptr[i] == '+')
		i++;
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		temp = (temp * 10) + (nptr[i] - '0');
		if (check_overflow(temp, signe) == -1)
			return (-1);
		i++;
	}
	return (temp * signe);
}
