/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   atoi.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tchartre <tchartre@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/12 09:02:00 by tchartre          #+#    #+#             */
/*   Updated: 2024/10/17 12:04:02 by tchartre         ###   ########.fr       */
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
