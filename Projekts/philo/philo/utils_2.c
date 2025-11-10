/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/02 10:53:08 by reriebsc          #+#    #+#             */
/*   Updated: 2025/08/02 11:32:27 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * @brief Vergleicht zwei Strings zeichenweise.
 *
 * Diese Funktion vergleicht die beiden übergebenen C-Strings `s1` und `s2`
 * lexikographisch. Sie iteriert durch beide Strings, solange die aktuellen
 * Zeichen gleich sind und keiner der Strings zu Ende ist. Sobald ein Unterschied
 * gefunden wird oder das Ende eines Strings erreicht ist, wird die Differenz der
 * beiden Zeichen (als `unsigned char`) zurückgegeben.
 *
 * @param s1 Zeiger auf den ersten nullterminierten String
 * @param s2 Zeiger auf den zweiten nullterminierten String
 *
 * @return Eine Ganzzahl:
 *         - 0, wenn die Strings gleich sind
 *         - <0, wenn `s1` lexikographisch vor `s2` liegt
 *         - >0, wenn `s1` lexikographisch nach `s2` liegt
 */
int	ft_strcmp(const char *s1, const char *s2)
{
	while (*s1 && (*s1 == *s2))
	{
		s1++;
		s2++;
	}
	return ((unsigned char)*s1 - (unsigned char)*s2);
}

/**
 * @brief Zyklus für einen einzelnen Philosophen (Spezialfall).
 *
 * Diese Funktion wird im Einzelthread für einen einzigen Philosophen ausgeführt.
 * Sie ruft zunächst `ft_start_single_philo` auf, um den ersten Gabel-Zugriff 
 * zu simulieren.
 * Danach wird in einer Schleife regelmäßig geprüft, 
 * ob der Philosoph verhungert ist
 * (mittels `ft_check_single_philo_death`). 
 * Die Schleife pausiert kurz mit `usleep(500)` zwischen den Checks, 
 * um CPU-Last zu reduzieren.
 *
 * @param arg Void-Zeiger auf eine `t_philo`-Struktur (wird intern umgewandelt)
 *
 * @return NULL nach Beendigung (wenn der Philosoph gestorben ist)
 */
void	*ft_one_philo_cycle(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	ft_start_single_philo(philo);
	while (1)
	{
		if (ft_check_single_philo_death(philo))
			break ;
		usleep(500);
	}
	return (NULL);
}
