/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 10:51:48 by reriebsc          #+#    #+#             */
/*   Updated: 2025/04/29 11:41:45 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <stdlib.h>
# include <unistd.h>
# include <string.h>
# include <stdio.h>
# include <sys/wait.h>
# include <fcntl.h>
# include <errno.h>
# include "../libft_extend/libft.h"

void		ft_parent_prozess(int *pipe_fd, char **argv, char **env);
void		ft_child_prozess(int *pipe_fd, char **argv, char **env);
void		ft_execute_cmd(char *cmd, char **env);
char		*ft_find_path(char *cmd, char **env);
char		*ft_getenv(char *name, char **env);
void		ft_free_cluster(char	**cluster);
void		ft_error(int x);
char		**ft_split_quotes(char *str);
char		*ft_unescape_quotes(char *str);

#endif