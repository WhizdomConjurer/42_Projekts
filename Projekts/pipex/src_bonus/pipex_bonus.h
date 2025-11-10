/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 11:47:51 by reriebsc          #+#    #+#             */
/*   Updated: 2025/05/07 12:05:58 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_BONUS_H
# define PIPEX_BONUS_H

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
void		ft_execute_cmd(char *cmd, char **env);
char		*ft_unescape_quotes(char *str);

#endif