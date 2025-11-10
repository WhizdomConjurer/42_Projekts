/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/13 12:25:48 by reriebsc          #+#    #+#             */
/*   Updated: 2025/08/02 11:35:12 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * @brief Konvertiert einen String in eine Ganzzahl (`int`).
 *
 * Diese Funktion wandelt eine Zeichenkette, die eine Zahl repräsentiert, 
 * in einen `int`-Wert um. Sie überspringt zunächst alle führenden Whitespaces 
 * (wie Leerzeichen, Tabs, Zeilenumbrüche etc.). Danach wird optional 
 * ein Vorzeichen (`+` oder `-`) erkannt. 
 * Anschließend werden Ziffern verarbeitet und der entsprechende 
 * Ganzzahlwert gebildet.
 *
 * @param str Zeiger auf den nullterminierten String, der die zu 
 * konvertierende Zahl enthält
 *
 * @return Die konvertierte Ganzzahl als `int`. Bei ungültigem 
 * Format wird 0 zurückgegeben. 
 *         Das Vorzeichen wird korrekt berücksichtigt.
 */
int	ft_atoi(const char *str)
{
	int	res;
	int	negative;

	negative = 1;
	res = 0;
	while (*str && (*str == ' ' || *str == '\f' || *str == '\v'
			|| *str == '\t' || *str == '\n' || *str == '\r'))
		str++;
	if (*str == '-')
		negative = -1;
	if (*str == '-' || *str == '+')
		str++;
	while (*str && (*str >= '0' && *str <= '9'))
	{
		res = res * 10 + (*str - 48);
		str++;
	}
	return (res * negative);
}

/**
 * @brief Ermittelt die Länge eines nullterminierten Strings.
 *
 * Diese Funktion zählt die Anzahl der Zeichen in einem C-String `s` 
 * bis zum ersten Nullzeichen (`'\0'`). Falls der übergebene Zeiger `NULL` ist, 
 * wird 0 zurückgegeben.
 *
 * @param s Zeiger auf den nullterminierten String
 *
 * @return Die Anzahl der Zeichen im String (ohne Nullterminator).
 *         Gibt 0 zurück, wenn der Zeiger `NULL` ist.
 */
size_t	ft_strlen(const char *s)
{
	size_t	len;

	if (!s)
		return (0);
	len = 0;
	while (s[len])
		len++;
	return (len);
}

/**
 * @brief Konvertiert eine `unsigned long long`-Zahl in einen dezimalen C-String.
 *
 * Diese Funktion erstellt eine nullterminierte Zeichenkette, die die übergebene 
 * Zahl `n` dezimal repräsentiert. Die Länge des resultierenden Strings 
 * (ohne Nullterminator) 
 * muss im Voraus als `l` angegeben werden. Die Funktion allokiert 
 * Speicher für den String 
 * und füllt ihn von hinten nach vorne mit den Ziffern der Zahl.
 *
 * @param n Die zu konvertierende `unsigned long long`-Zahl
 * @param l Die Anzahl der Ziffern, die `n` hat 
 * (Voraussetzung: korrekt berechnet)
 *
 * @return Zeiger auf den allokierten nullterminierten String bei Erfolg,
 *         `NULL` bei Speicherfehler.
 *
 * @note Die Verantwortung für die Speicherfreigabe liegt beim Aufrufer.
 *       Es wird keine Gültigkeitsprüfung für `l` durchgeführt.
 */
static char	*get_ulltoa_str(unsigned long long n, int l)
{
	int		l2;
	char	*str;

	str = (char *)malloc((l + 1) * sizeof(char));
	if (!str)
		return (NULL);
	l2 = l;
	while (0 < l--)
	{
		str[l] = (n % 10) + '0';
		n /= 10;
	}
	str[l2] = '\0';
	return (str);
}

char	*ft_ulltoa(unsigned long long n)
{
	int					l;
	unsigned long long	n_copy;

	l = 1;
	n_copy = n;
	if (n != 0)
	{
		l = 0;
		while (n_copy > 0)
		{
			n_copy /= 10;
			l++;
		}
	}
	return (get_ulltoa_str(n, l));
}

/**
 * @brief Gibt die vergangene Zeit in Millisekunden seit Simulationsstart zurück.
 *
 * Beim ersten Aufruf wird ein Start-Zeitstempel gespeichert. 
 * Jeder weitere Aufruf
 * berechnet die Differenz zum Startzeitpunkt, also wie viele Millisekunden
 * seit Simulationsbeginn vergangen sind.
 *
 * @return Zeit in Millisekunden (long long) seit Start der Simulation
 */
long long	get_timestamp(t_shared *shared)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000 + tv.tv_usec / 1000) - shared->start_time);
}
