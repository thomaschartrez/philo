/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tchartre <tchartre@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/12 14:15:03 by tchartre          #+#    #+#             */
/*   Updated: 2024/10/17 12:17:52 by tchartre         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

int	philos_input_data(t_philos *philos, char **arg)
{
	philos->num_philos = ft_atoi(arg[1]);
	philos->hunger = (pthread_mutex_t *)malloc(sizeof(pthread_mutex_t));
	if (philos->hunger == NULL)
		return (-1);
	philos->eatentex = (pthread_mutex_t *)malloc(sizeof(pthread_mutex_t));
	if (philos->eatentex == NULL)
		return (free(philos->hunger), -1);
	if (pthread_mutex_init(philos->hunger, NULL))
		return (free(philos->hunger), free(philos->eatentex), -1);
	if (pthread_mutex_init(philos->eatentex, NULL))
		return (free(philos->hunger), free(philos->eatentex), -1);
	philos->time_die = ft_atoi(arg[2]);
	philos->time_eat = ft_atoi(arg[3]);
	philos->time_sleep = ft_atoi(arg[4]);
	philos->last_meal = get_current_time();
	philos->sleep = 0;
	philos->eaten = 0;
	philos->dead = &philos->table->dead_flag;
	return (0);
}

void	free_philo_init(int i, t_philos *philos, int size, t_table *table)
{
	while (i >= 0)
	{
		pthread_mutex_destroy(philos[i].hunger);
		pthread_mutex_destroy(philos[i].eatentex);
		free(philos->eatentex);
		free(philos->hunger);
		i--;
	}
	pthread_mutex_destroy(&table->mutex);
	pthread_mutex_destroy(table->dead_status);
	pthread_mutex_destroy(table->eatentex);
	free(table->dead_status);
	free(table->eatentex);
	while (size >= 0)
	{
		size--;
		pthread_mutex_destroy(&table->forks[size]);
	}
}

int	init_philos(t_table *table, t_philos *philos, char **arg)
{
	size_t	i;

	i = 0;
	while (i < (size_t)ft_atoi(arg[1]))
	{
		philos[i].id = i + 1;
		philos[i].table = table;
		if (philos_input_data(&philos[i], arg) == -1)
			return (free_philo_init(i - 1, philos, ft_atoi(arg[1]), table), -1);
		i++;
	}
	return (0);
}

int	prepare_table(t_philos *philos, t_table *table, char **arg)
{
	size_t	i;

	table->philos = philos;
	if (pthread_mutex_init(&table->mutex, NULL))
		return (-1);
	table->dead_status = (pthread_mutex_t *) malloc(sizeof(pthread_mutex_t));
	if (table->dead_status == NULL)
		return (pthread_mutex_destroy(&table->mutex), -1);
	if (pthread_mutex_init(table->dead_status, NULL))
		return (pthread_mutex_destroy(&table->mutex), free(table->dead_status), -1);
	table->eatentex = (pthread_mutex_t *) malloc(sizeof(pthread_mutex_t));
	if (table->dead_status == NULL)
		return (pthread_mutex_destroy(table->dead_status)
			, pthread_mutex_destroy(&table->mutex), free(table->dead_status), -1);
	if (pthread_mutex_init(table->eatentex, NULL))
		return (pthread_mutex_destroy(table->dead_status), pthread_mutex_destroy(&table->mutex)
			, free(table->dead_status), free(table->eatentex), -1);
	i = 0;
	table->forks = (pthread_mutex_t *)
		malloc(sizeof(pthread_mutex_t) * ft_atoi(arg[1]));
	if (table->forks == NULL)
		return (pthread_mutex_destroy(table->eatentex) ,pthread_mutex_destroy(table->dead_status)
			, pthread_mutex_destroy(&table->mutex), free(table->dead_status), free(table->eatentex), -1);
	while (i < (size_t)ft_atoi(arg[1]))
	{
		if (pthread_mutex_init(&table->forks[i], NULL))
			return (pthread_mutex_destroy(table->eatentex) ,pthread_mutex_destroy(table->dead_status)
				, pthread_mutex_destroy(&table->mutex), free(table->dead_status), free(table->eatentex)
				, free(table->forks), -1);
		i++;
	}
	table->dead_flag = 0;
	if (arg[5])
		table->num_of_meals = ft_atoi(arg[5]);
	else
		table->num_of_meals = -1;
	return (0);
}

int	check_args(int argc, char **arg)
{
	if (argc < 5 || argc > 6)
		return (printf("Usage:\n./philo"" 5 500 600 800\n"));
	if (ft_atoi(arg[1]) <= 0 || ft_atoi(arg[1]) > 200
		|| ft_isnum(arg[2]))
		return (printf("Invalid number of philosophers\n"));
	if (ft_atoi(arg[2]) < 60 || ft_isnum(arg[2]))
		return (printf("Invalid time to die\n"));
	if (ft_atoi(arg[3]) < 60 || ft_isnum(arg[3]))
		return (printf("Invalid time to eat\n"));
	if (ft_atoi(arg[4]) < 60 || ft_isnum(arg[4]))
		return (printf("Invalid time to sleep\n"));
	if (argc == 6 && (ft_atoi(arg[5]) <= 0 || ft_isnum(arg[5])))
		return (printf("Invalid eat times\n"));
	return (0);
}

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

int	action_sleeping(size_t milliseconds)
{
	size_t	start;

	start = get_current_time();
	while ((get_current_time() - start) < milliseconds)
		usleep(50);
	return (0);
}

int	get_current_time(void)
{
	struct timeval	time;

	if (gettimeofday(&time, NULL) == -1)
		write(2, "gettimeofday() error\n", 2);
	return (time.tv_sec * 1000 + time.tv_usec / 1000);
}
