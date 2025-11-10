/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_rotation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/29 15:48:57 by reriebsc          #+#    #+#             */
/*   Updated: 2025/08/08 14:28:47 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	ft_init_philo(t_philo *philo)
{
	philo->last_meal_t = get_timestamp(philo->shared_resources);
	philo->slept_time = 0;
	philo->eated_rounds = 0;
}

static bool	ft_execute_cycle(t_philo *philo)
{
	if (philo->id % 2 == 0)
		ft_eat(philo, philo->right_fork, philo->left_fork);
	else
		ft_eat(philo, philo->right_fork, philo->left_fork);
	if (!ft_simulation_check(philo))
		return (false);
	ft_log_activity(philo, "is sleeping", NULL, NULL);
	bettersleep(philo->time_to_sleep, philo);
	if (!ft_simulation_check(philo))
		return (false);
	ft_log_activity(philo, "is thinking", NULL, NULL);
	usleep(100);
	return (true);
}

void	*ft_philo_cycle(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->id % 2 != 0)
		usleep((philo->time_to_eat * 1000) / 2);
	while (ft_simulation_check(philo))
	{
		if (!ft_execute_cycle(philo))
			break ;
		if (ft_verify_death(philo, NULL, NULL))
			return (NULL);
	}
	return (NULL);
}

bool	ft_check_single_philo_death(t_philo *philo)
{
	long long	current_time;
	long long	last_meal;

	current_time = get_timestamp(philo->shared_resources);
	pthread_mutex_lock(&philo->meal_mutex);
	last_meal = philo->last_meal_t;
	pthread_mutex_unlock(&philo->meal_mutex);
	if (current_time - last_meal >= philo->time_to_die)
	{
		pthread_mutex_lock(&(philo->shared_resources->simulation_mutex));
		if (!philo->shared_resources->simulation_active)
		{
			pthread_mutex_unlock(&(philo->shared_resources->simulation_mutex));
			return (true);
		}
		philo->shared_resources->simulation_active = 0;
		pthread_mutex_unlock(&(philo->shared_resources->simulation_mutex));
		ft_log_activity(philo, "died", NULL, NULL);
		return (true);
	}
	return (false);
}

void	ft_start_single_philo(t_philo *philo)
{
	ft_log_activity(philo, "has taken a fork", NULL, NULL);
	pthread_mutex_lock(&philo->meal_mutex);
	philo->last_meal_t = get_timestamp(philo->shared_resources);
	pthread_mutex_unlock(&philo->meal_mutex);
}
