/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   death_verify.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/02 10:07:37 by reriebsc          #+#    #+#             */
/*   Updated: 2025/08/08 11:57:56 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long long	get_last_meal_time(t_philo *philo)
{
	long long	last_meal;

	pthread_mutex_lock(&philo->meal_mutex);
	last_meal = philo->last_meal_t;
	pthread_mutex_unlock(&philo->meal_mutex);
	return (last_meal);
}

static void	log_philo_death(t_philo *philo)
{
	pthread_mutex_lock(&(philo->shared_resources->log_mutex));
	printf("%lld %d died\n", get_timestamp(philo->shared_resources), philo->id);
	pthread_mutex_unlock(&(philo->shared_resources->log_mutex));
}

void	unlock_forks(pthread_mutex_t *fork1, pthread_mutex_t *fork2)
{
	if (fork1)
		pthread_mutex_unlock(fork1);
	if (fork2)
		pthread_mutex_unlock(fork2);
}

static bool	stop_simulation(t_philo *philo)
{
	pthread_mutex_lock(&(philo->shared_resources->simulation_mutex));
	if (!philo->shared_resources->simulation_active)
	{
		pthread_mutex_unlock(&(philo->shared_resources->simulation_mutex));
		return (false);
	}
	philo->shared_resources->simulation_active = 0;
	pthread_mutex_unlock(&(philo->shared_resources->simulation_mutex));
	return (true);
}

bool	ft_verify_death(t_philo *philo, pthread_mutex_t *fork1,
		pthread_mutex_t *fork2)
{
	long long	last_meal;
	long long	now;

	(void)fork1;
	(void)fork2;
	last_meal = get_last_meal_time(philo);
	now = get_timestamp(philo->shared_resources);
	if ((now - last_meal) >= philo->time_to_die)
	{
		if (!stop_simulation(philo))
			return (false);
		log_philo_death(philo);
		return (true);
	}
	return (false);
}
