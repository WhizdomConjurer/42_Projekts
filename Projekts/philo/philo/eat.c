/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   eat.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/02 10:17:14 by reriebsc          #+#    #+#             */
/*   Updated: 2025/08/08 14:31:46 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static bool	ft_take_forks(t_philo *philo, pthread_mutex_t *fork1,
		pthread_mutex_t *fork2)
{
	if (!ft_simulation_check(philo) || ft_verify_death(philo, NULL, NULL))
		return (false);
	pthread_mutex_lock(fork1);
	ft_log_activity(philo, "has taken a fork", NULL, NULL);
	if (!ft_simulation_check(philo))
	{
		pthread_mutex_unlock(fork1);
		return (false);
	}
	pthread_mutex_lock(fork2);
	ft_log_activity(philo, "has taken a fork", NULL, NULL);
	if (!ft_simulation_check(philo))
	{
		pthread_mutex_unlock(fork2);
		pthread_mutex_unlock(fork1);
		return (false);
	}
	return (true);
}

static void	ft_update_meal(t_philo *philo)
{
	pthread_mutex_lock(&philo->eated_rounds_m);
	if (philo->eated_rounds != -1)
		philo->eated_rounds++;
	pthread_mutex_unlock(&philo->eated_rounds_m);
}

void	ft_eat(t_philo *philo, pthread_mutex_t *fork1, pthread_mutex_t *fork2)
{
	if (ft_verify_death(philo, NULL, NULL) || !ft_simulation_check(philo))
		return ;
	ft_log_activity(philo, "is thinking", NULL, NULL);
	if (!ft_take_forks(philo, fork1, fork2))
		return ;
	if (ft_verify_death(philo, NULL, NULL) || !ft_simulation_check(philo))
	{
		pthread_mutex_unlock(fork2);
		pthread_mutex_unlock(fork1);
		return ;
	}
	pthread_mutex_lock(&philo->meal_mutex);
	philo->last_meal_t = get_timestamp(philo->shared_resources);
	pthread_mutex_unlock(&philo->meal_mutex);
	ft_log_activity(philo, "is eating", NULL, NULL);
	ft_update_meal(philo);
	bettersleep(philo->time_to_eat, philo);
	pthread_mutex_unlock(fork2);
	pthread_mutex_unlock(fork1);
}

void	bettersleep(int ms, t_philo *phi)
{
	int	now;

	if (ft_verify_death(phi, NULL, NULL))
		return ;
	pthread_mutex_lock(&phi->shared_resources->simulation_mutex);
	if (!phi->shared_resources->simulation_active)
	{
		pthread_mutex_unlock(&phi->shared_resources->simulation_mutex);
		return ;
	}
	pthread_mutex_unlock(&phi->shared_resources->simulation_mutex);
	if (ft_verify_death(phi, NULL, NULL))
		return ;
	now = get_timestamp(phi->shared_resources);
	while ((get_timestamp(phi->shared_resources) - now) < ms)
	{
		if (ft_verify_death(phi, NULL, NULL))
			return ;
		usleep(500);
		if (ft_verify_death(phi, NULL, NULL))
			return ;
		if (!ft_simulation_check(phi))
			break ;
	}
}
