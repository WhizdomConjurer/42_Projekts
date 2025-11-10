/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helperfunktions.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 08:46:19 by reriebsc          #+#    #+#             */
/*   Updated: 2025/04/29 08:50:36 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	ft_error(int x)
{
	if (x == 1)
		exit(127);
	if (x == 0)
	{
		perror("input");
		exit(1);
	}
	perror(strerror(errno));
	exit(EXIT_FAILURE);
}

void	ft_free_cluster(char	**cluster)
{
	int	i;

	i = -1;
	while (cluster[++i])
		free(cluster[i]);
	free(cluster);
}

char	*ft_getenv(char *name, char **env)
{
	size_t	i;
	size_t	j;
	char	*str;

	i = 0;
	while (env[i])
	{
		j = 0;
		while (env[i][j] && env[i][j] != '=')
			j++;
		str = ft_substr(env[i], 0, j);
		if (ft_strncmp(str, name, j) == 0)
		{
			free(str);
			return (env[i] + j + 1);
		}
		free(str);
		i++;
	}
	return ("/usr/bin");
}

char	*ft_find_path(char *cmd, char **env)
{
	int		i;
	char	**path_all;
	char	*sub_path;
	char	*exe_path;

	i = 0;
	path_all = ft_split(ft_getenv("PATH", env), ':');
	while (path_all[i])
	{
		sub_path = ft_strjoin(path_all[i], "/");
		exe_path = ft_strjoin(sub_path, cmd);
		free(sub_path);
		if (access(exe_path, F_OK | X_OK) == 0)
		{
			ft_free_cluster(path_all);
			return (exe_path);
		}
		free(exe_path);
		i++;
	}
	return (ft_free_cluster(path_all), NULL);
}

char	*ft_unescape_quotes(char *str)
{
	char	*new_str;
	int		i;
	int		j;

	i = 0;
	j = 0;
	new_str = malloc(sizeof(char) * (ft_strlen(str) + 1));
	if (!new_str)
		return (NULL);
	while (str[i])
	{
		if (str[i] == '\\' && (str[i + 1] == '"' || str[i + 1] == '\''))
			i++;
		new_str[j++] = str[i++];
	}
	new_str[j] = '\0';
	return (new_str);
}
