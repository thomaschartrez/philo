/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_routine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tchartre <tchartre@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/24 06:44:30 by tchartre          #+#    #+#             */
/*   Updated: 2024/10/16 05:47:09 by tchartre         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

void	*routine(void *arg)
{
	t_philos	*philo;

	philo = (t_philos *)arg;
	if (philo->id % 2 == 0)
		action_sleeping(1);
	if (ft_one_philo(philo))
		return (arg);
	while (!philosophers_state(philo))
	{
		eating(philo);
		philo_sleep(philo);
		sophos(philo);
	}
	return (arg);
}

void	eating(t_philos *philo)
{
	pthread_mutex_t	*next_fork;
	pthread_mutex_t	*own_fork;

	own_fork = &philo->table->forks[(philo->id - 1) % philo->num_philos];
	next_fork = &philo->table->forks[(philo->id) % philo->num_philos];
	if (philo->id % 2 == 0)
	{
		next_fork = own_fork;
		own_fork = &philo->table->forks[(philo->id) % philo->num_philos];
	}
	pthread_mutex_lock(own_fork);
	thread_printf(philo, "has taken a fork");
	pthread_mutex_lock(next_fork);
	thread_printf(philo, "has taken a fork");
	thread_printf(philo, "is eating");
	pthread_mutex_lock(philo->mealtex);
	philo->last_meal = get_current_time();
	pthread_mutex_lock(philo->table->eatentex);
	philo->eaten++;
	pthread_mutex_unlock(philo->table->eatentex);
	pthread_mutex_unlock(philo->mealtex);
	action_sleeping(philo->time_eat);
	pthread_mutex_unlock(own_fork);
	pthread_mutex_unlock(next_fork);
}

void	philo_sleep(t_philos *philo)
{
	thread_printf(philo, "is sleeping");
	action_sleeping(philo->time_sleep);
}

void	sophos(t_philos *philo)
{
	thread_printf(philo, "is thinking");
}