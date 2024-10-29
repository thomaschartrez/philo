/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tchartre <tchartre@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/12 14:15:03 by tchartre          #+#    #+#             */
/*   Updated: 2024/10/29 13:06:17 by tchartre         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

int	philos_input_data_part2(t_philos *philos, char **arg)
{
	philos->time_die = ft_atoi(arg[2]);
	philos->time_eat = ft_atoi(arg[3]);
	philos->time_sleep = ft_atoi(arg[4]);
	philos->last_meal = get_current_time();
	philos->sleep = 0;
	philos->eaten = 0;
	philos->dead = &philos->table->dead_flag;
	return (0);
}

int	philos_input_data(t_philos *philos, char **arg)
{
	philos->num_philos = ft_atoi(arg[1]);
	philos->hunger = (pthread_mutex_t *)malloc(sizeof(pthread_mutex_t));
	if (philos->hunger == NULL)
		return (-1);
	philos->eatnb = (pthread_mutex_t *)malloc(sizeof(pthread_mutex_t));
	if (philos->eatnb == NULL)
		return (free(philos->hunger), -1);
	if (pthread_mutex_init(philos->hunger, 0))
		return (free(philos->hunger), free(philos->eatnb), -1);
	if (pthread_mutex_init(philos->eatnb, 0))
		return (free(philos->hunger), free(philos->eatnb)
			, pthread_mutex_destroy(philos->hunger), -1);
	philos->fork = (pthread_mutex_t *)malloc(sizeof(pthread_mutex_t));
	if (philos->fork == NULL)
		return (free(philos->hunger), free(philos->eatnb)
			, pthread_mutex_destroy(philos->hunger)
			, pthread_mutex_destroy(philos->eatnb), -1);
	if (pthread_mutex_init(philos->fork, 0))
		return (free(philos->hunger), free(philos->eatnb), free(philos->fork)
			, pthread_mutex_destroy(philos->hunger)
			, pthread_mutex_destroy(philos->eatnb), -1);
	return (philos_input_data_part2(philos, arg));
}

void	free_philo_init(int i, t_philos *philos, int size, t_table *table)
{
	while (i >= 0)
	{
		pthread_mutex_destroy(philos[i].hunger);
		pthread_mutex_destroy(philos[i].eatnb);
		pthread_mutex_destroy(philos[i].fork);
		free(philos[i].eatnb);
		free(philos[i].fork);
		free(philos[i].hunger);
		i--;
	}
	pthread_mutex_destroy(&table->mutex);
	pthread_mutex_destroy(table->dead_status);
	pthread_mutex_destroy(table->eatnb);
	free(table->dead_status);
	free(table->eatnb);
	size++;
}

int	init_philos(t_table *table, t_philos *philos, char **arg)
{
	int	i;

	i = 0;
	while (i < ft_atoi(arg[1]))
	{
		philos[i].id = i + 1;
		philos[i].table = table;
		if (philos_input_data(&philos[i], arg) == -1)
			return (free_philo_init(i - 1, philos, ft_atoi(arg[1]), table), -1);
		i++;
	}
	i = 0;
	while (i + 1 < ft_atoi(arg[1]))
	{
		philos[i].next_fork = philos[i + 1].fork;
		i++;
	}
	philos[i].next_fork = philos[0].fork;
	return (0);
}

int	prepare_table(t_philos *philos, t_table *table, char **arg)
{
	table->philos = philos;
	if (pthread_mutex_init(&table->mutex, 0))
		return (-1);
	table->dead_status = (pthread_mutex_t *) malloc(sizeof(pthread_mutex_t));
	if (table->dead_status == NULL)
		return (pthread_mutex_destroy(&table->mutex), -1);
	if (pthread_mutex_init(table->dead_status, 0))
		return (pthread_mutex_destroy(&table->mutex)
			, free(table->dead_status), -1);
	table->eatnb = (pthread_mutex_t *) malloc(sizeof(pthread_mutex_t));
	if (table->dead_status == NULL)
		return (pthread_mutex_destroy(table->dead_status)
			, pthread_mutex_destroy(&table->mutex)
			, free(table->dead_status), -1);
	if (pthread_mutex_init(table->eatnb, 0))
		return (pthread_mutex_destroy(table->dead_status)
			, pthread_mutex_destroy(&table->mutex)
			, free(table->dead_status), free(table->eatnb), -1);
	if (arg[5])
		table->num_of_meals = ft_atoi(arg[5]);
	else
		table->num_of_meals = -1;
	return (table->dead_flag = 0, 0);
}
