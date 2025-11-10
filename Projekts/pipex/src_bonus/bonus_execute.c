/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bonus_execute.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 11:48:55 by reriebsc          #+#    #+#             */
/*   Updated: 2025/05/07 12:08:47 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

static void	ft_handle_invalid_cmd(char **cmd_s)
{
	ft_putstr_fd("pipex: ", 2);
	ft_putstr_fd(": command not found\n", 2);
	if (cmd_s)
		ft_free_cluster(cmd_s);
	exit(127);
}

static void	ft_unescape_cmd(char **cmd_s)
{
	int		i;
	char	*tmp;

	i = 0;
	while (cmd_s[i])
	{
		tmp = ft_unescape_quotes(cmd_s[i]);
		free(cmd_s[i]);
		cmd_s[i] = tmp;
		i++;
	}
}

static void	ft_exec_path(char **cmd_s, char **env)
{
	if (access(cmd_s[0], X_OK) != 0)
	{
		ft_putstr_fd("pipex: ", 2);
		perror(cmd_s[0]);
		ft_free_cluster(cmd_s);
		exit(126);
	}
	execve(cmd_s[0], cmd_s, env);
	perror(cmd_s[0]);
	ft_free_cluster(cmd_s);
	exit(127);
}

static char	*ft_find_exec_path(char **cmd_s, char **env)
{
	char	*path;

	if (!env || !*env)
	{
		path = ft_strjoin("/bin/", cmd_s[0]);
		if (access(path, X_OK) == -1)
		{
			free(path);
			path = ft_strjoin("/usr/bin/", cmd_s[0]);
		}
	}
	else
		path = ft_find_path(cmd_s[0], env);
	return (path);
}

void	ft_execute_cmd(char *cmd, char **env)
{
	char	**cmd_s;
	char	*path;

	if (!cmd || !*cmd)
		ft_handle_invalid_cmd(NULL);
	cmd_s = ft_split_quotes(cmd);
	if (!cmd_s || !cmd_s[0])
		ft_handle_invalid_cmd(cmd_s);
	ft_unescape_cmd(cmd_s);
	if (ft_strchr(cmd_s[0], '/'))
		ft_exec_path(cmd_s, env);
	path = ft_find_exec_path(cmd_s, env);
	if (!path || access(path, X_OK) == -1)
	{
		ft_putstr_fd("pipex: ", 2);
		ft_putstr_fd(cmd_s[0], 2);
		ft_putstr_fd(": command not found\n", 2);
		ft_free_cluster(cmd_s);
		free(path);
		exit(127);
	}
	execve(path, cmd_s, env);
	perror(cmd_s[0]);
	ft_free_cluster(cmd_s);
	return (free(path), exit(127));
}
