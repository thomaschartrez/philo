/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tchartre <tchartre@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/12 14:10:54 by tchartre          #+#    #+#             */
/*   Updated: 2024/10/29 12:51:58 by tchartre         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

# include <pthread.h>
# include <stdio.h>
# include <unistd.h>
# include <sys/time.h>
# include <stdlib.h>

typedef struct s_philos
{
	int				id;
	pthread_t		thread;
	int				num_philos;
	pthread_mutex_t	*hunger;
	pthread_mutex_t	*eatnb;
	pthread_mutex_t	*fork;
	int				time_die;
	int				time_eat;
	int				time_sleep;
	int				last_meal;
	int				sleep;
	int				eaten;
	int				*dead;
	struct s_table	*table;
	pthread_mutex_t	*next_fork;
}				t_philos;

typedef struct s_table
{
	pthread_t		table;
	t_philos		*philos;
	pthread_mutex_t	mutex;
	pthread_mutex_t	*dead_status;
	pthread_mutex_t	*eatnb;
	int				num_of_meals;
	unsigned long	time;
	int				dead_flag;
}				t_table;

int		ft_atoi(char *nptr);

int		prepare_table(t_philos *philos, t_table *table, char **arg);
int		init_philos(t_table *table, t_philos *philos, char **arg);
void	free_philo_init(int i, t_philos *philos, int size, t_table *table);
int		philos_input_data(t_philos *philos, char **arg);
int		philos_input_data_part2(t_philos *philos, char **arg);

int		check_args(int argc, char **arg);
void	end_meal(t_table *table, t_philos *philos);
int		start_meal(t_table *table, t_philos *philos);
void	join_all(t_table *table, int j);

int		action(size_t milliseconds);
int		get_current_time(void);

void	*waiter(void *arg);
int		check_eaten(t_philos *philo);
int		philo_dead(t_philos *philo);
int		is_philo_die(t_philos *philo);
int		check_philo_dead(t_philos *philo);

void	eating(t_philos *philo);
void	*routine(void *philo);

void	thread_printf(t_philos *philo, char	*msg);
void	print_philos(t_philos *philo);

int		ft_one_philo(t_philos *philo);
int		ft_strcmp(char *s1, char *s2);
int		ft_isnum(char *str);
size_t	ft_strlen(char *str);

#endif
