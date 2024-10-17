/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   method.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tchartre <tchartre@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/24 07:04:52 by tchartre          #+#    #+#             */
/*   Updated: 2024/10/17 12:22:57 by tchartre         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

int	check_philo_dead(t_philos *philo)
{
	pthread_mutex_lock(philo->table->dead_status);
	if (*philo->dead)
	{
		pthread_mutex_unlock(philo->table->dead_status);
		return (1);
	}
	pthread_mutex_unlock(philo->table->dead_status);
	return (0);
}

int	is_philo_die(t_philos *philo)
{
	pthread_mutex_lock(philo->hunger);
	if (get_current_time() - philo->last_meal > philo->time_die)
	{
		pthread_mutex_unlock(philo->hunger);
		return (1);
	}
	pthread_mutex_unlock(philo->hunger);
	return (0);
}

int	philo_dead(t_philos *philo)
{
	int	i;

	i = 0;
	while (i < philo[0].num_philos)
	{
		if (is_philo_die(&philo[i]))
		{
			pthread_mutex_lock(philo->table->dead_status);
			if (!*philo->dead)
			{
				pthread_mutex_unlock(philo->table->dead_status);
				thread_printf(philo, "died");
				pthread_mutex_lock(philo->table->dead_status);
				*philo->dead = 1;
				pthread_mutex_unlock(philo->table->dead_status);
			}
			return (1);
		}
		i++;
	}
	return (0);
}

int	check_eaten(t_philos *philo)
{
	int	i;
	int	total;

	i = 0;
	total = 0;
	while (i < philo[0].num_philos)
	{
		pthread_mutex_lock(philo->table->eatentex);
		if (philo[i].eaten >= philo->table->num_of_meals
			&& philo->table->num_of_meals != -1)
			total++;
		pthread_mutex_unlock(philo->table->eatentex);
		i++;
	}
	if (total == (int)philo[0].num_philos)
	{
		pthread_mutex_lock(philo->table->dead_status);
		*philo->dead = 1;
		pthread_mutex_unlock(philo->table->dead_status);
		return (1);
	}
	return (0);
}

void	*waiter(void *arg)
{
	t_philos	*philos;

	philos = (t_philos *)arg;
	while (1)
		if (philo_dead(philos) || check_eaten(philos))
			break ;
	return (arg);
}
