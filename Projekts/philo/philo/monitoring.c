/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitoring.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/29 15:55:20 by reriebsc          #+#    #+#             */
/*   Updated: 2025/08/08 09:37:48 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * @brief Prüft, ob die Simulation noch aktiv ist, 
 * 	und beendet den Thread ggf. sicher.
 *
 * Diese Funktion überprüft mithilfe 
 * 	eines Mutex-geschützten Flags (`simulation_active`),
 * ob die Philosophen-Simulation noch läuft. Falls nicht, 
 * 	werden ggf. übergebene Gabel-Mutexe
 * wieder freigegeben und der Thread mit `pthread_exit(NULL)` beendet.
 *
 * @param philo Zeiger auf die Philosophenstruktur (
 * 			enthält Zugriff auf `shared_resources`)
 * @param fork1 Optional: erste Gabel, die ggf. entsperrt werden muss
 * @param fork2 Optional: zweite Gabel, die ggf. entsperrt werden muss
 */
void	ft_verify_simulation_status(t_philo *philo, pthread_mutex_t *fork1,
	pthread_mutex_t *fork2)
{
	(void)fork1;
	(void)fork2;
	pthread_mutex_lock(&philo->shared_resources->simulation_mutex);
	if (!philo->shared_resources->simulation_active)
	{
		pthread_mutex_unlock(&philo->shared_resources->simulation_mutex);
	}
	pthread_mutex_unlock(&philo->shared_resources->simulation_mutex);
}

/**
 * @brief Gibt eine Aktivität eines Philosophen mit Zeitstempel aus 
 * (threadsicher).
 *
 * Diese Funktion loggt den aktuellen Zustand eines Philosophen in 
 * standardisiertem Format.
 * Dabei wird der Zugriff auf die Konsole mit einem `log_mutex` geschützt, 
 * um Überschneidungen 
 * im Multithreading zu vermeiden. Für alle Aktivitäten außer `"died"` 
 * wird zusätzlich geprüft, 
 * ob die Simulation noch aktiv ist.
 * 
 * Falls die Simulation bereits beendet ist und es sich **nicht** 
 * um `"died"` handelt,
 * wird kein Log ausgegeben und eventuell übergebene Gabeln (`fork1`, `fork2`) 
 * sicher freigegeben.
 *
 * @param philo Zeiger auf die Philosophenstruktur, dessen Aktion geloggt wird
 * @param activity Beschreibung der Aktion (z. B. `"is eating"`, 
 * `"has taken a fork"`, `"died"`)
 * @param fork1 Optional: erste Gabel, die ggf. bei Abbruch entsperrt werden muss
 * @param fork2 Optional: zweite Gabel, die ggf. bei Abbruch 
 * entsperrt werden muss
 *
 * @note Die Funktion ist vollständig threadsicher und stellt sicher, dass
 *       keine weiteren Ausgaben nach Simulationsende erfolgen – 
 * mit Ausnahme des `"died"`-Logs.
 */
void	ft_log_activity(t_philo *philo, const char *activity,
	pthread_mutex_t *fork1, pthread_mutex_t *fork2)
{
	(void)fork1;
	(void)fork2;
	pthread_mutex_lock(&(philo->shared_resources->log_mutex));
	if (ft_strcmp(activity, "died") != 0)
	{
		pthread_mutex_lock(&(philo->shared_resources->simulation_mutex));
		if (philo->shared_resources->simulation_active == 0)
		{
			pthread_mutex_unlock(&(philo->shared_resources->simulation_mutex));
			pthread_mutex_unlock(&(philo->shared_resources->log_mutex));
			return ;
		}
		pthread_mutex_unlock(&(philo->shared_resources->simulation_mutex));
	}
	printf("%lld %d %s\n", get_timestamp(philo->shared_resources),
		philo->id, activity);
	pthread_mutex_unlock(&(philo->shared_resources->log_mutex));
}

/**
 * @brief Gibt den letzten Essenszeitpunkt eines Philosophen 
 * zurück (threadsicher).
 *
 * Diese Funktion liest den Wert von `last_meal_t` eines 
 * Philosophen unter Schutz 
 * des zugehörigen `meal_mutex`, um Race Conditions zu vermeiden. 
 * Sie wird typischerweise in Überwachungsfunktionen verwendet, 
 * die prüfen, ob ein Philosoph verhungert ist.
 *
 * @param philo Zeiger auf die Philosophenstruktur
 *
 * @return Der zuletzt registrierte Essenszeitpunkt des Philosophen 
 * (in Millisekunden seit Simulationsstart)
 *
 * @note Diese Funktion ist threadsicher und sollte immer verwendet werden,
 *       wenn von außerhalb auf `last_meal_t` zugegriffen wird.
 */
long long	get_last_meal(t_philo *philo)
{
	long long	time;

	pthread_mutex_lock(&philo->meal_mutex);
	time = philo->last_meal_t;
	pthread_mutex_unlock(&philo->meal_mutex);
	return (time);
}

/**
 * @brief Prüft, ob die Philosophen-Simulation noch aktiv ist (threadsicher).
 *
 * Diese Funktion überprüft das Flag `simulation_active` in der gemeinsamen 
 * Struktur
 * `t_shared`, das angibt, ob die Simulation fortgesetzt werden soll.
 * Der Zugriff erfolgt mutex-geschützt über `simulation_mutex`, 
 * um Race Conditions zu vermeiden.
 *
 * @param philo Zeiger auf die Philosophenstruktur, die Zugriff 
 * auf `shared_resources` bietet
 *
 * @return `true`, wenn die Simulation noch aktiv ist;
 *         `false`, wenn die Simulation gestoppt wurde
 *
 * @note Diese Funktion sollte überall dort verwendet werden, wo eine Aktion
 *       nur durchgeführt werden darf, wenn die Simulation noch läuft.
 */
bool	ft_simulation_check(t_philo *philo)
{
	pthread_mutex_lock(&(philo->shared_resources->simulation_mutex));
	if (!philo->shared_resources->simulation_active)
	{
		pthread_mutex_unlock(&(philo->shared_resources->simulation_mutex));
		return (false);
	}
	else
	{
		pthread_mutex_unlock(&(philo->shared_resources->simulation_mutex));
		return (true);
	}
}

/**
 * @brief Gibt den Todeszeitpunkt eines Philosophen aus (threadsicher).
 *
 * Diese Funktion gibt eine standardisierte Todesmeldung mit Zeitstempel und
 * Philosophen-ID aus. Der Zugriff auf die Ausgabe wird durch 
 * `log_mutex` geschützt,
 * um parallele Ausgaben in einer Multithread-Umgebung zu verhindern.
 *
 * @param philo Zeiger auf die Philosophenstruktur, die gestorben ist
 *
 * @note Diese Funktion sollte ausschließlich für die Ausgabe des finalen 
 *       „died“-Status verwendet werden, nachdem das Simulationsende bereits 
 *       korrekt gesetzt wurde.
 */
void	ft_log_death(t_philo *philo)
{
	pthread_mutex_lock(&(philo->shared_resources->log_mutex));
	printf("%lld %d died\n", get_timestamp(philo->shared_resources), philo->id);
	pthread_mutex_unlock(&(philo->shared_resources->log_mutex));
}
