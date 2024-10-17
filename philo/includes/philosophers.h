/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tchartre <tchartre@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/12 14:10:54 by tchartre          #+#    #+#             */
/*   Updated: 2024/10/17 12:17:52 by tchartre         ###   ########.fr       */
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
	pthread_mutex_t	*eatentex;
	int				time_die;
	int				time_eat;
	int				time_sleep;
	int				last_meal;
	int				sleep;
	int				eaten;
	int				*dead;
	struct s_table	*table;
}				t_philos;

typedef struct s_table
{
	pthread_t		table;
	t_philos		*philos;
	pthread_mutex_t	mutex;
	pthread_mutex_t	*dead_status;
	pthread_mutex_t	*eatentex;
	pthread_mutex_t	*forks;
	int				num_of_meals;
	unsigned long	time;
	int				dead_flag;
}				t_table;


int		check_args(int ac, char **arg);
size_t	ft_strlen(char *str);
int		ft_atoi(char *nptr);
int		ft_isnum(char *str);

int		action_sleeping(size_t milliseconds);
int		get_current_time(void);

void	start_meal(t_table *table, t_philos *philos, char **av);
void	end_meal(t_table *table, t_philos *philos, char **av);

int		philos_input_data(t_philos *philos, char **arg);
int		init_philos(t_table *table, t_philos *philos, char **arg);
int		prepare_table(t_philos *philos, t_table *table, char **arg);

int		main(int ac, char **av);

void	*routine(void *arg);
void	eating(t_philos *philos);
void	philo_sleep(t_philos *philo);
void	sophos(t_philos *philo);

int		ft_one_philo(t_philos *philo);
int		ft_strcmp(char *s1, char *s2);
void	print_philos(t_philos *philo);
void	thread_printf(t_philos *philo, char	*msg);

int		check_philo_dead(t_philos *philo);
int		is_philo_die(t_philos *philo);
int		philo_dead(t_philos *philo);
void	*waiter(void *arg);

#endif
