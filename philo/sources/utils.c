/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tchartre <tchartre@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/17 12:23:53 by tchartre          #+#    #+#             */
/*   Updated: 2024/10/17 12:24:27 by tchartre         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

size_t	ft_strlen(char *str)
{
	size_t	size;

	size = 0;
	if (!str)
		return (-1);
	while (str[size])
		size++;
	return (size);
}

int	ft_isnum(char *str)
{
	int	i;

	i = 0;
	if (!str)
		return (-1);
	while (str[i])
	{
		if (str[i] < '0' || str[i++] > '9')
			return (1);
	}
	return (0);
}

int	ft_strcmp(char *s1, char *s2)
{
	int	i;

	i = 0;
	if (!s1 || !s2)
		return (-1);
	while (s1[i] && s2[i] && s1[i] == s2[i])
		++i;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

int	ft_one_philo(t_philos *philo)
{
	action_sleeping(1);
	if (philo->num_philos == 1)
	{
		thread_printf(philo, "has taken a fork");
		action_sleeping(philo->time_die);
		thread_printf(philo, "died");
		pthread_mutex_lock(philo->table->dead_status);
		*philo->dead = 1;
		pthread_mutex_unlock(philo->table->dead_status);
		return (0);
	}
	return (0);
}
