/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tchartre <tchartre@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/12 14:10:54 by tchartre          #+#    #+#             */
/*   Updated: 2024/10/16 02:22:17 by tchartre         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

# include <pthread.h>
# include <stdio.h>
# include <unistd.h>
# include <sys/time.h>
# include <stdlib.h>

# define MAX_PHILOS 200

typedef struct s_philos
{
	int				id;
	pthread_t		thread;
	size_t			num_philos;
	pthread_mutex_t	*mealtex;
	pthread_mutex_t	*eatentex;
	size_t			time_die;
	size_t			time_eat;
	size_t			time_sleep;
	size_t			last_meal;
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
	pthread_mutex_t	*deadtex;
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

int		ft_usleep(size_t milliseconds);
size_t	get_current_time(void);

void	start_meal(t_table *table, t_philos *philos, char **av);
void	end_meal(t_table *table, t_philos *philos, char **av);

int		philos_input_data(t_philos *philos, char **arg);
int		init_philos(t_table *table, t_philos *philos, char **arg);
int		prepare_table(t_philos *philos, t_table *table, char **arg);

int		main(int ac, char **av);

void	*routine(void *arg);
void	gluttony(t_philos *philos);
void	rivotril(t_philos *philo);
void	sophos(t_philos *philo);

int		ft_one_philo(t_philos *philo);
int		ft_strcmp(char *s1, char *s2);
void	print_philos(t_philos *philo);
void	thread_printf(t_philos *philo, char	*msg);

int		philosophers_state(t_philos *philo);
int		philosopher_dead(t_philos *philo);
int		philo_dead(t_philos *philo);
void	*waiter(void *arg);

#endif
