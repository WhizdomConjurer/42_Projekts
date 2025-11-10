/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 11:55:54 by reriebsc          #+#    #+#             */
/*   Updated: 2025/05/07 13:45:55 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

static void	ft_here_doc_input(char *limiter, int write_fd)
{
	char	*line;

	line = get_next_line(0);
	while (line)
	{
		if (ft_strncmp(line, limiter, ft_strlen(limiter)) == 0
			&& line[ft_strlen(limiter)] == '\n')
		{
			free(line);
			exit(EXIT_SUCCESS);
		}
		write(write_fd, line, ft_strlen(line));
		free(line);
		line = get_next_line(0);
	}
	exit(EXIT_SUCCESS);
}

void	ft_here_doc(char *limiter, int argc)
{
	pid_t	pid;
	int		fd[2];

	if (argc < 6)
		exit(127);
	if (pipe(fd) == -1)
		perror("pipe");
	pid = fork();
	if (pid == -1)
		perror("fork");
	if (pid == 0)
	{
		close(fd[0]);
		ft_here_doc_input(limiter, fd[1]);
	}
	else
	{
		close(fd[1]);
		dup2(fd[0], STDIN_FILENO);
		wait(NULL);
	}
}

void	ft_process(char *cmd, char **env)
{
	pid_t	pid;
	int		p_fd[2];

	if (pipe(p_fd) == -1)
		perror("pipe");
	pid = fork();
	if (pid == -1)
		perror("fork");
	if (pid == 0)
	{
		close(p_fd[0]);
		dup2(p_fd[1], STDOUT_FILENO);
		ft_execute_cmd(cmd, env);
	}
	else
	{
		close(p_fd[1]);
		dup2(p_fd[0], STDIN_FILENO);
		waitpid(pid, NULL, 0);
	}
}

int	main(int ac, char **av, char **env)
{
	int		x;
	int		fd_in;
	int		fd_out;

	if (ac >= 5)
	{
		if (ft_strncmp(av[1], "here_doc", 8) == 0)
		{
			fd_out = open(av[ac - 1], O_WRONLY | O_CREAT | O_APPEND, 0777);
			ft_here_doc(av[2], ac);
			x = 3;
		}
		else
		{
			fd_in = open(av[1], O_RDONLY, 0777);
			fd_out = open(av[ac - 1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
			dup2(fd_in, STDIN_FILENO);
			x = 2;
		}
		while (x < ac - 2)
			ft_process(av[x++], env);
		dup2(fd_out, STDOUT_FILENO);
		ft_execute_cmd(av[ac - 2], env);
	}
}
