/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tchartre <tchartre@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/12 09:28:03 by tchartre          #+#    #+#             */
/*   Updated: 2024/10/29 13:05:02 by tchartre         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

void	join_all(t_table *table, int j)
{
	int	i;

	i = 0;
	while (i < j)
		pthread_join(table->philos[i++].thread, NULL);
	pthread_join(table->table, NULL);
}

int	start_meal(t_table *table, t_philos *philos)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	if (pthread_create(&table->table, NULL, waiter, table->philos) != 0)
		return (write(2, "pthread_create Error\n", 21), 1);
	table->time = get_current_time();
	while (i < table->philos->num_philos)
	{
		if (pthread_create(&table->philos[i].thread, NULL,
				routine, &table->philos[i]) != 0)
		{
			write(2, "pthread_create Error\n", 21);
			philos[0].time_die = 0;
			break ;
		}
		i++;
		j++;
	}
	join_all(table, j);
	return (0);
}

void	end_meal(t_table *table, t_philos *philos)
{
	int	i;

	i = 0;
	pthread_mutex_destroy(&table->mutex);
	pthread_mutex_destroy(table->dead_status);
	free(table->dead_status);
	pthread_mutex_destroy(table->eatnb);
	free(table->eatnb);
	while (i < table->philos->num_philos)
	{
		pthread_mutex_destroy(philos[i].hunger);
		free(philos[i].hunger);
		pthread_mutex_destroy(philos[i].eatnb);
		free(philos[i].eatnb);
		pthread_mutex_destroy(philos[i].fork);
		free(philos[i].fork);
		i++;
	}
}

int	check_args(int argc, char **arg)
{
	if (argc < 5 || argc > 6)
		return (printf("invalid arg number: ./philo 5 500 600 800\n"));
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

int	main(int ac, char **av)
{
	t_table		table;
	t_philos	philos[200];

	if (check_args(ac, av))
		return (1);
	if (prepare_table(philos, &table, av) == -1)
		return (1);
	if (init_philos(&table, philos, av) == -1)
		return (free(table.dead_status), free(table.eatnb), 1);
	start_meal(&table, philos);
	end_meal(&table, philos);
	return (0);
}
