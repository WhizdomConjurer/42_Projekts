/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/13 12:25:41 by reriebsc          #+#    #+#             */
/*   Updated: 2025/08/07 15:41:18 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <limits.h>
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>
# include <stdbool.h>

typedef struct s_input
{
	int				ac;
	char			**av;
}					t_input;

typedef struct s_shared
{
	pthread_mutex_t	log_mutex;
	pthread_mutex_t	simulation_mutex;
	int				simulation_active;
	long long		start_time;
}					t_shared;

typedef struct s_philo
{
	int				id;
	int				time_to_eat;
	int				time_to_sleep;
	int				time_to_die;
	int				rounds_need_to_eat;
	int				eated_rounds;
	long long		last_meal_t;
	long long		slept_time;
	bool			have_forks;
	pthread_mutex_t	eated_rounds_m;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	pthread_mutex_t	meal_mutex;
	t_shared		*shared_resources;
}				t_philo;

void			ft_init_philo(t_philo *philo);
int				ft_atoi(const char *str);
void			not_valid_parm_number(void);
void			not_vald_param_value(void);
size_t			ft_strlen(const char *s);
char			*ft_ulltoa(unsigned long long n);
long long		get_timestamp(t_shared *shared);
void			*ft_philo_cycle(void *arg);
void			ft_verify_simulation_status(t_philo *philo,
					pthread_mutex_t *fork1, pthread_mutex_t *fork2);
void			ft_log_activity(t_philo *philo, const char *activity,
					pthread_mutex_t *fork1, pthread_mutex_t *fork2);
bool			ft_verify_death(t_philo *philo, pthread_mutex_t *fork1,
					pthread_mutex_t *fork2);
void			bettersleep(int ms, t_philo *phi);
bool			ft_simulation_check(t_philo *philo);
void			ft_log_death(t_philo *philo);
void			*ft_one_philo_cycle(void *arg);
int				ft_strcmp(const char *s1, const char *s2);
void			ft_eat(t_philo *philo, pthread_mutex_t *fork1,
					pthread_mutex_t *fork2);
t_philo			*ft_init_philos(int number_of_philosophers,
					pthread_mutex_t *forks, t_philo *f_tmpl,
					t_shared *shared_resources);
int				ft_create_threads(int nbr, t_philo *philos, pthread_t *threads);
void			ft_wait_for_sim_end(t_shared *shared, t_philo *philos,
					int number_of_philosophers);
int				ft_handle_single_philo(t_philo *philo, t_shared *shared);
bool			ft_check_single_philo_death(t_philo *philo);
void			ft_start_single_philo(t_philo *philo);
bool			ft_param_validation(t_input input, t_philo *phi,
					int *philo_nbr, t_shared *shared);
void			unlock_forks(pthread_mutex_t *fork1, pthread_mutex_t *fork2);

#endif