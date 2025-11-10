/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 11:14:56 by reriebsc          #+#    #+#             */
/*   Updated: 2025/05/21 10:48:22 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

int	ft_duplication_in_stack(t_stack **stack)
{
	t_stack	*current;
	t_stack	*check;

	if (!stack || !*stack)
		return (0);
	current = *stack;
	while (current)
	{
		check = current->next;
		while (check)
		{
			if (current->value == check->value)
				return (1);
			check = check->next;
		}
		current = current->next;
	}
	return (0);
}

int	ft_int_range(char **tokens)
{
	int		i;
	long	num;

	i = 0;
	while (tokens[i])
	{
		num = ft_atol(tokens[i]);
		if (num < INT_MIN || num > INT_MAX)
			return (1);
		++i;
	}
	return (0);
}

int	ft_parser(int ac, char **tokens, t_stack **stack_a)
{
	int	status;

	status = 0;
	if (ft_int_range(tokens) == 1)
		status = 1;
	if (ft_stack_create(tokens, stack_a) == 1 && status == 0)
		status = 1;
	if (ft_duplication_in_stack(stack_a) == 1 && status == 0)
		status = 1;
	if (ac == 2)
		ft_token_free(tokens);
	if (status == 1)
		return (1);
	return (0);
}
