/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prozess.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 09:07:05 by reriebsc          #+#    #+#             */
/*   Updated: 2025/05/07 11:32:33 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	ft_child_prozess(int *pipe_fd, char **argv, char **env)
{
	int	input_file;
	int	dev_null;

	input_file = open(argv[1], O_RDONLY, 0777);
	if (input_file == -1)
	{
		ft_putstr_fd("pipex: ", 2);
		perror(argv[1]);
		dev_null = open("/dev/null", O_RDONLY);
		dup2(dev_null, STDIN_FILENO);
		close(dev_null);
	}
	else
	{
		dup2(input_file, STDIN_FILENO);
		close(input_file);
	}
	dup2(pipe_fd[1], STDOUT_FILENO);
	close(pipe_fd[0]);
	ft_execute_cmd(argv[2], env);
}

void	ft_parent_prozess(int *pipe_fd, char **argv, char **env)
{
	int	output_file;

	output_file = open(argv[4], O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (output_file == -1)
		ft_error(0);
	dup2(pipe_fd[0], STDIN_FILENO);
	dup2(output_file, STDOUT_FILENO);
	close(pipe_fd[1]);
	ft_execute_cmd(argv[3], env);
}
