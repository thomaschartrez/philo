/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_routine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tchartre <tchartre@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/24 06:44:30 by tchartre          #+#    #+#             */
/*   Updated: 2024/10/29 13:14:59 by tchartre         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

void	*routine(void *philo)
{
	if (ft_one_philo((t_philos *)philo))
		return (philo);
	if (((t_philos *)philo)->id % 2 != 0)
		action(((t_philos *)philo)->time_eat - 20);
	while (!check_philo_dead((t_philos *)philo))
	{
		eating((t_philos *)philo);
		thread_printf((t_philos *)philo, "is sleeping");
		action(((t_philos *)philo)->time_sleep);
		thread_printf((t_philos *)philo, "is thinking");
	}
	return ((t_philos *)philo);
}

void	eating(t_philos *philo)
{
	pthread_mutex_lock(philo->fork);
	thread_printf(philo, "has taken a fork");
	pthread_mutex_lock(philo->next_fork);
	thread_printf(philo, "has taken a fork");
	thread_printf(philo, "is eating");
	pthread_mutex_lock(philo->hunger);
	philo->last_meal = get_current_time();
	pthread_mutex_lock(philo->table->eatnb);
	philo->eaten++;
	pthread_mutex_unlock(philo->table->eatnb);
	pthread_mutex_unlock(philo->hunger);
	action(philo->time_eat);
	pthread_mutex_unlock(philo->next_fork);
	pthread_mutex_unlock(philo->fork);
}
