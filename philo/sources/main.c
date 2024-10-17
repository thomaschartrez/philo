/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tchartre <tchartre@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/12 09:28:03 by tchartre          #+#    #+#             */
/*   Updated: 2024/10/17 12:17:52 by tchartre         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

void	start_meal(t_table *table, t_philos *philos, char **av)
{
	int	i;

	(void) av;
	(void) philos;
	i = 0;
	if (pthread_create(&table->table, NULL, waiter, table->philos) != 0)
		write(2, "Error\n", 7);
	table->time = get_current_time();
	while (i < table->philos->num_philos)
	{
		if (pthread_create(&table->philos[i].thread, NULL,
				routine, &table->philos[i]) != 0)
		{
			write(2, "Error\n", 7);
			break ;
		}
		i++;
	}
	i = 0;
	while (i < table->philos->num_philos)
	{
		pthread_join(table->philos[i].thread, NULL);
		i++;
	}
	pthread_join(table->table, NULL);
}

void	end_meal(t_table *table, t_philos *philos, char **av)
{
	int	i;

	i = 0;
	(void) av;
	pthread_mutex_destroy(&table->mutex);
	pthread_mutex_destroy(table->dead_status);
	free(table->dead_status);
	pthread_mutex_destroy(table->eatentex);
	free(table->eatentex);
	while (i < table->philos->num_philos)
	{
		pthread_mutex_destroy(philos[i].hunger);
		free(philos[i].hunger);
		pthread_mutex_destroy(philos[i].eatentex);
		free(philos[i].eatentex);
		pthread_mutex_destroy(&table->forks[i]);
		i++;
	}
	free(table->forks);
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
		return (free(table.dead_status), free(table.eatentex)
			, free(table.forks), 1);
	start_meal(&table, philos, av);
	end_meal(&table, philos, av);
	return (0);
}
