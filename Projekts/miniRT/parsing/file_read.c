/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_read.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 16:14:27 by reriebsc          #+#    #+#             */
/*   Updated: 2025/10/08 14:02:06 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/minirt.h"

static void	print_parsing_progress(t_rt_minirt *base)
{
	ft_putstr_fd("\rParsed ", 1);
	ft_putnbr_fd(base -> obj_count, 1);
	ft_putstr_fd(" objects and ", 1);
	ft_putnbr_fd(base -> light_count, 1);
	ft_putstr_fd(" lights ", 1);
}

static int	rt_file_check(char *path)
{
	size_t	len;

	len = ft_strlen(path);
	if (len < 3)
		return (0);
	len -= 3;
	return (ft_strncmp(path + len, ".rt", 3) == 0);
}

static char	*rt_line_sanitizer(char *line)
{
	int		i;
	char	*tmp;

	i = -1;
	tmp = line;
	while (tmp && tmp[++i])
		if (tmp[i] == '\t' || tmp[i] == '\n')
			tmp[i] = ' ';
	line = ft_strtrim(tmp, " ");
	free(tmp);
	return (line);
}

static int	rt_file_read(int fd, t_rt_minirt *miniRT)
{
	int		ret;

	ret = 0;
	while (ret != 1)
	{
		print_parsing_progress(miniRT);
		miniRT->l_nbr++;
		free(miniRT->line);
		miniRT->line = get_next_line(fd);
		if (!miniRT->line)
			break ;
		if (miniRT->line[0] == '#' || miniRT->line[0] == '\n')
			continue ;
		miniRT->line = rt_line_sanitizer(miniRT->line);
		if (rt_main_parse(miniRT->line, miniRT))
		{
			ret = 1;
			ft_error_print(ERR_PS);
		}
	}
	free(miniRT->line);
	printf("\n");
	rt_expand_cylinders(miniRT);
	close(fd);
	return (ret);
}

int	rt_file_open(t_rt_minirt *miniRT, char *path)
{
	int	fd;

	fd = 0;
	if (path == NULL)
		printf("[no path specified, reading from stdin]\n");
	else
	{
		if (!rt_file_check(path))
			return (!ft_error_print(ERR_NO_RT_FIL));
		fd = open(path, O_RDONLY);
		if (fd == -1)
			return (!ft_error_print(ERR_FIL_NF));
	}
	return (!rt_file_read(fd, miniRT));
}
