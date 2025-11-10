/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/13 12:25:44 by reriebsc          #+#    #+#             */
/*   Updated: 2025/08/08 12:52:49 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

bool	ft_param_validation(t_input input, t_philo *phi,
		int *philo_nbr, t_shared *shared)
{
	if (input.ac < 5 || input.ac > 6)
		return (not_valid_parm_number(), false);
	*philo_nbr = ft_atoi(input.av[1]);
	phi->time_to_die = ft_atoi(input.av[2]);
	phi->time_to_eat = ft_atoi(input.av[3]);
	phi->time_to_sleep = ft_atoi(input.av[4]);
	phi->eated_rounds = 0;
	phi->rounds_need_to_eat = INT_MAX;
	if (input.ac == 6)
		phi->rounds_need_to_eat = ft_atoi(input.av[5]);
	if ((phi->rounds_need_to_eat < -1 || phi->eated_rounds < 0)
		|| phi->time_to_die <= 0 || phi->time_to_eat <= 0
		|| phi->time_to_sleep <= 0 || *philo_nbr < 1)
		return (not_vald_param_value(), false);
	pthread_mutex_init(&(shared->log_mutex), NULL);
	pthread_mutex_init(&(shared->simulation_mutex), NULL);
	shared->simulation_active = 1;
	return (true);
}

t_philo	*ft_init_philos(int number_of_philosophers,
			pthread_mutex_t *forks, t_philo *f_tmpl, t_shared *shared_resources)
{
	int		i;
	t_philo	*philos;

	philos = malloc((number_of_philosophers) * sizeof(t_philo));
	if (!philos)
		return (NULL);
	i = 0;
	while (number_of_philosophers > i)
		pthread_mutex_init(&forks[i++], NULL);
	i = 0;
	while (number_of_philosophers > i++)
	{
		philos[i - 1] = *f_tmpl;
		philos[i - 1].id = i;
		philos[i - 1].left_fork = &forks[i - 1];
		philos[i - 1].right_fork = &forks[0];
		philos[i - 1].last_meal_t = 0;
		pthread_mutex_init(&philos[i - 1].meal_mutex, NULL);
		pthread_mutex_init(&philos[i - 1].eated_rounds_m, NULL);
		if (i != number_of_philosophers)
			philos[i - 1].right_fork = &forks[i];
		philos[i - 1].shared_resources = shared_resources;
	}
	ft_init_philo(philos);
	return (philos);
}

int	ft_create_threads(int nbr, t_philo *philos, pthread_t *threads)
{
	int	i;

	i = 0;
	while (i < nbr)
	{
		if (pthread_create(&threads[i], NULL, ft_philo_cycle, &philos[i]))
			return (1);
		i++;
	}
	return (0);
}

void	ft_wait_for_sim_end(t_shared *shared, t_philo *philos,
			int number_of_philosophers)
{
	int	sim_state;
	int	i;
	int	x;

	sim_state = 1;
	usleep(500);
	while (sim_state)
	{
		i = -1;
		pthread_mutex_lock(&(shared->simulation_mutex));
		sim_state = shared->simulation_active;
		pthread_mutex_unlock(&(shared->simulation_mutex));
		x = 0;
		while (++i < number_of_philosophers)
		{
			pthread_mutex_lock(&philos[i].eated_rounds_m);
			x += (philos[i].eated_rounds >= philos[i].rounds_need_to_eat);
			pthread_mutex_unlock(&philos[i].eated_rounds_m);
		}
		if (x < number_of_philosophers)
			continue ;
		pthread_mutex_lock(&(shared->simulation_mutex));
		shared->simulation_active = 0;
		pthread_mutex_unlock(&(shared->simulation_mutex));
	}
}

int	ft_handle_single_philo(t_philo *philo, t_shared *shared)
{
	pthread_t	thread;

	philo->last_meal_t = get_timestamp(shared);
	if (pthread_create(&thread, NULL, ft_one_philo_cycle, philo))
		return (1);
	pthread_join(thread, NULL);
	return (0);
}
