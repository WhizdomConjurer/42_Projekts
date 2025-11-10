/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/15 12:11:29 by reriebsc          #+#    #+#             */
/*   Updated: 2025/04/29 09:15:10 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static void	check_args_and_pipe(int argc, int pipe_fd[2])
{
	if (argc != 5)
	{
		ft_putstr_fd("Usage: ./pipex file1 cmd1 cmd2 file2\n", 2);
		ft_error(0);
	}
	if (pipe(pipe_fd) == -1)
		ft_error(7);
}

void	start_child_process(int pipe_fd[2], char **argv, char **env, int *pid1)
{
	*pid1 = fork();
	if (*pid1 == -1)
		ft_error(7);
	if (*pid1 == 0)
		ft_child_prozess(pipe_fd, argv, env);
}

void	start_parent_process(int pipe_fd[2], char **argv, char **env, int *pid2)
{
	*pid2 = fork();
	if (*pid2 == -1)
		ft_error(7);
	if (*pid2 == 0)
		ft_parent_prozess(pipe_fd, argv, env);
}

static void	close_and_wait(int pipe_fd[2], int pid1, int pid2)
{
	int	status;
	int	status2;

	close(pipe_fd[0]);
	close(pipe_fd[1]);
	waitpid(pid1, &status, 0);
	waitpid(pid2, &status2, 0);
	if (WIFEXITED(status2))
		exit(WEXITSTATUS(status2));
	else
		exit(1);
}

int	main(int argc, char **argv, char **env)
{
	int	pipe_fd[2];
	int	pid1;
	int	pid2;

	check_args_and_pipe(argc, pipe_fd);
	start_child_process(pipe_fd, argv, env, &pid1);
	start_parent_process(pipe_fd, argv, env, &pid2);
	close_and_wait(pipe_fd, pid1, pid2);
}

// int	main(int argc, char **argv, char **env)
// {
// 	int	pipe_fd[2];
// 	int	pid1;
// 	int	pid2;
// 	int	status;
// 	int	status2;

// 	if (argc != 5)
// 	{
// 		ft_putstr_fd("Usage: ./pipex file1 cmd1 cmd2 file2\n", 2);
// 		ft_error(0);
// 	}
// 	if (pipe(pipe_fd) == -1)
// 		ft_error(7);
// 	pid1 = fork();
// 	if (pid1 == -1)
// 		ft_error(7);
// 	if (pid1 == 0)
// 		ft_child_prozess(pipe_fd, argv, env);
// 	pid2 = fork();
// 	if (pid2 == -1)
// 		ft_error(7);
// 	if (pid2 == 0)
// 		ft_parent_prozess(pipe_fd, argv, env);
// 	close(pipe_fd[0]);
// 	close(pipe_fd[1]);
// 	waitpid(pid1, &status, 0);
// 	waitpid(pid2, &status2, 0);
// 	if (WIFEXITED(status2))
// 		exit(WEXITSTATUS(status2));
// 	else
// 		exit(1);
// }
