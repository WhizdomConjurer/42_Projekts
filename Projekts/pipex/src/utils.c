/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 12:24:55 by reriebsc          #+#    #+#             */
/*   Updated: 2025/04/29 10:12:35 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static int	ft_is_space(char c)
{
	return (c == ' ' || c == '\t' || c == '\n');
}

static char	*handle_quoted_token(char **str, char quote_char)
{
	char	*start;
	int		len;

	(*str)++;
	start = *str;
	len = 0;
	while (**str)
	{
		if (**str == '\\' && *(*str + 1) == quote_char)
		{
			(*str) += 2;
			len += 2;
		}
		else if (**str == quote_char)
			break ;
		else
		{
			(*str)++;
			len++;
		}
	}
	if (**str == quote_char)
		(*str)++;
	return (ft_substr(start, 0, len));
}

static char	*handle_unquoted_token(char **str)
{
	char	*start;
	int		len;

	start = *str;
	len = 0;
	while (**str && !ft_is_space(**str))
	{
		(*str)++;
		len++;
	}
	return (ft_substr(start, 0, len));
}

char	**ft_split_quotes(char *str)
{
	char	**tokens;
	int		i;

	i = 0;
	tokens = malloc(sizeof(char *) * (ft_strlen(str) + 1));
	if (!tokens)
		return (NULL);
	while (*str)
	{
		while (ft_is_space(*str))
			str++;
		if (!*str)
			break ;
		if (*str == '\'' || *str == '"')
			tokens[i++] = handle_quoted_token(&str, *str);
		else
			tokens[i++] = handle_unquoted_token(&str);
	}
	tokens[i] = NULL;
	return (tokens);
}
