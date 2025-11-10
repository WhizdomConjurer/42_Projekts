/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/02 10:21:30 by reriebsc          #+#    #+#             */
/*   Updated: 2025/08/02 12:08:07 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * @brief Startet die Philosophen-Simulation, erzeugt Threads und wartet 
 * auf deren Abschluss.
 *
 * Diese Funktion ist der zentrale Einstiegspunkt zur Ausführung 
 * der Philosophen-Simulation.
 * Sie erstellt einen Thread für jeden Philosophen (außer bei nur 
 * einem Philosophen, 
 * der separat behandelt wird), wartet auf das Ende der Simulation
 * und führt anschließend
 * einen `pthread_join` für alle Philosophen durch. Der benötigte Speicher 
 * für die Thread-IDs
 * wird dynamisch allokiert und am Ende wieder freigegeben.
 *
 * @param number_of_philosophers Die Anzahl der zu simulierenden Philosophen
 * @param philos Zeiger auf ein Array von initialisierten `t_philo`-Strukturen
 * @param shared_resources Zeiger auf die globale Ressourcenstruktur `t_shared`
 *
 * @return `0` bei erfolgreicher Ausführung, `1` bei Speicher- oder Threadfehlern
 *
 * @note Bei nur einem Philosophen wird `ft_handle_single_philo` verwendet, 
 *       da dieser Sonderfall einen separaten Ablauf benötigt.
 */
static int	ft_execute_phils(int number_of_philosophers,
	t_philo *philos, t_shared *shared_resources)
{
	pthread_t	*threads;
	int			i;

	threads = malloc(number_of_philosophers * sizeof(pthread_t));
	if (!threads)
		return (1);
	if (number_of_philosophers == 1)
		return (ft_handle_single_philo(&philos[0], shared_resources));
	if (ft_create_threads(number_of_philosophers, philos, threads))
		return (free(threads), 1);
	ft_wait_for_sim_end(shared_resources, philos, number_of_philosophers);
	i = 0;
	while (i < number_of_philosophers)
		pthread_join(threads[i++], NULL);
	return (free(threads), 0);
}

/**
 * @brief Initialisiert grundlegende Werte eines Philosophen-Templates und 
 * validiert die Eingabeparameter.
 *
 * Diese Funktion setzt Standardwerte (`eated_rounds`, `last_meal_t`) 
 * im übergebenen Philosophen-Template `ph_tmpl` und ruft anschließend 
 * `ft_param_validation` auf, um die Argumente zu überprüfen und 
 * weitere Initialisierungen im `t_shared`-Strukt vorzunehmen.
 *
 * @param input Struktur, die `argc` und `argv` enthält
 * @param ph_tmpl Zeiger auf eine `t_philo`-Struktur, die als Vorlage 
 * für alle Philosophen dient
 * @param philo_nbr Zeiger auf eine Ganzzahl, in die die Anzahl 
 * der Philosophen geschrieben wird
 * @param shared Zeiger auf die globale Ressourcenstruktur `t_shared`
 *
 * @return `1`, wenn die Initialisierung und Validierung erfolgreich war;
 *         `0`, wenn ungültige Eingaben erkannt wurden
 *
 * @note Diese Funktion dient der Vorbereitung des Simulations-Setups und 
 *       wird üblicherweise im `main`-Ablauf vor der Thread-Erstellung 
 * aufgerufen.
 */
static int	init_and_validate(t_input input,
	t_philo *ph_tmpl, int *philo_nbr, t_shared *shared)
{
	ph_tmpl->eated_rounds = 0;
	ph_tmpl->last_meal_t = 0;
	if (!ft_param_validation(input, ph_tmpl, philo_nbr, shared))
		return (0);
	return (1);
}

/**
 * @brief Setzt den globalen Startzeitpunkt der Simulation (in Millisekunden).
 *
 * Diese Funktion liest die aktuelle Systemzeit mithilfe von `gettimeofday`
 * und speichert sie als Startzeitpunkt (`start_time`) in Millisekunden 
 * in der gemeinsamen Struktur `t_shared`.
 *
 * Dieser Wert dient als Referenzzeitpunkt für alle Zeitstempel 
 * in der Simulation,
 * insbesondere für Logging, Lebenszeitüberwachung und Ablaufsteuerung.
 *
 * @param shared Zeiger auf die globale Ressourcenstruktur `t_shared`, 
 *        in der der Startzeitpunkt gespeichert wird
 *
 * @note Die Funktion sollte **einmalig** vor dem Start der Philosophen-Threads
 *       aufgerufen werden, um konsistente Zeitvergleiche zu gewährleisten.
 */
static void	set_simulation_start_time(t_shared *shared)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	shared->start_time = (tv.tv_sec * 1000) + (tv.tv_usec / 1000);
}

/**
 * @brief Gibt Ressourcen der Simulation frei und zerstört 
 * alle verwendeten Mutexes.
 *
 * Diese Funktion sorgt für eine saubere Beendigung der Simulation, indem sie:
 * – alle Gabel-Mutexes (`forks`) zerstört,
 * – globale Mutexes (`log_mutex`, `simulation_mutex`) zerstört,
 * – und den dynamisch allokierten Speicher für `philos` und `forks` freigibt.
 *
 * Sie wird typischerweise am Ende der `main`-Funktion oder 
 * bei Abbruch aufgerufen,
 * um Speicherlecks und undefiniertes Verhalten zu vermeiden.
 *
 * @param philos Zeiger auf das Array der Philosophenstrukturen
 * @param forks Zeiger auf das Array der Fork-Mutexes
 * @param philo_nbr Anzahl der Philosophen (und damit der Forks)
 * @param shared Zeiger auf die gemeinsame Ressourcenstruktur `t_shared`
 */
static void	cleanup(t_philo *philos, pthread_mutex_t *forks,
	int philo_nbr, t_shared *shared)
{
	int	i;

	i = 0;
	while (i < philo_nbr)
		pthread_mutex_destroy(&forks[i++]);
	pthread_mutex_destroy(&shared->log_mutex);
	pthread_mutex_destroy(&shared->simulation_mutex);
	free(forks);
	free(philos);
}

/**
 * @brief Einstiegspunkt der Philosophen-Simulation.
 *
 * Diese Funktion führt alle notwendigen Initialisierungsschritte aus, 
 * startet die Simulation der Philosophen und sorgt anschließend für die 
 * korrekte Freigabe aller Ressourcen.
 *
 * Ablauf:
 * 1. Validierung und Initialisierung von Eingabeparametern (`init_and_validate`)
 * 2. Speicherreservierung für Forks (`malloc`)
 * 3. Setzen des Simulationsstart-Zeitpunkts (`set_simulation_start_time`)
 * 4. Initialisierung aller Philosophen (`ft_init_philos`)
 * 5. Start und Ablauf der Simulation (`ft_execute_phils`)
 * 6. Aufräumen aller Ressourcen (`cleanup`)
 *
 * Bei jedem kritischen Schritt wird auf Fehler geprüft. 
 * Im Fehlerfall wird `1` zurückgegeben, sonst `0`.
 *
 * @param ac Anzahl der Programmargumente (`argc`)
 * @param av Array der Programmargumente (`argv`)
 *
 * @return `0` bei erfolgreicher Ausführung, `1` bei Fehlern während 
 * Initialisierung oder Ablauf
 */
int	main(int ac, char **av)
{
	t_philo			ph_tmpl;
	t_philo			*philos;
	t_shared		shared;
	int				philo_nbr;
	pthread_mutex_t	*forks;

	if (!init_and_validate((t_input){ac, av}, &ph_tmpl, &philo_nbr, &shared))
		return (1);
	forks = malloc((philo_nbr + 1) * sizeof(pthread_mutex_t));
	set_simulation_start_time(&shared);
	philos = ft_init_philos(philo_nbr, forks, &ph_tmpl, &shared);
	if (!philos || !forks)
		return (1);
	if (ft_execute_phils(philo_nbr, philos, &shared))
		return (1);
	cleanup(philos, forks, philo_nbr, &shared);
	return (0);
}
