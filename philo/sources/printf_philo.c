/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   printf_philo.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tchartre <tchartre@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/17 12:21:22 by tchartre          #+#    #+#             */
/*   Updated: 2024/10/17 12:21:44 by tchartre         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

void	print_philos(t_philos *philo)
{
	int	i;

	i = 0;
	while (i < philo[0].num_philos)
	{
		printf("philo: %i\n", i + 1);
		printf("philo->num_philos:""[%i]\n", philo[i].num_philos);
		printf("philo->time-die:""  [%i]\n", philo[i].time_die);
		printf("philo->time-eat:""  [%i]\n", philo[i].time_eat);
		printf("philo->time-sleep:""[%i]\n", philo[i].time_sleep);
		printf("philo->sleep:""[%i]\n", philo[i].sleep);
		printf("philo->eat:""[%i]\n", philo[i].eaten);
		printf("philo->dead:""[%i]\n", *philo[i].dead);
		printf("\n");
		i++;
	}
	printf("\n");
}

void	thread_printf(t_philos *philo, char	*msg)
{
	pthread_mutex_lock(&philo->table->mutex);
	pthread_mutex_lock(philo->table->dead_status);
	if (!*philo->dead)
	{
		printf("%4zi ", get_current_time() - philo->table->time);
		if (ft_strcmp(msg, "has taken a fork") == 0)
			printf("%i ""%s\n", philo->id, msg);
		else if (ft_strcmp(msg, "is eating") == 0)
			printf("%i ""%s\n", philo->id, msg);
		else if (ft_strcmp(msg, "is sleeping") == 0)
			printf("%i ""%s\n", philo->id, msg);
		else if (ft_strcmp(msg, "is thinking") == 0)
			printf("%i ""%s\n", philo->id, msg);
		else if (ft_strcmp(msg, "died") == 0)
			printf("%i %s\n", philo->id, msg);
	}
	pthread_mutex_unlock(philo->table->dead_status);
	pthread_mutex_unlock(&philo->table->mutex);
}
