/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_free_create.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 11:31:35 by reriebsc          #+#    #+#             */
/*   Updated: 2025/05/21 10:48:24 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	ft_token_free(char **tokens)
{
	int	i;

	i = 0;
	while (tokens[i])
		free(tokens[i++]);
	free(tokens);
}

t_stack	*ft_node_create(int x)
{
	t_stack	*node;

	node = malloc(sizeof(t_stack));
	if (!node)
		return (NULL);
	node->value = x;
	node->next = NULL;
	return (node);
}

int	ft_stack_create(char **tokens, t_stack **stack_a)
{
	t_stack	*new_node;
	t_stack	*tail;
	long	n;
	int		i;

	i = 0;
	while (tokens[i])
	{
		n = ft_atol(tokens[i]);
		if (n < INT_MIN || n > INT_MAX)
			return (1);
		new_node = ft_node_create((int)n);
		if (!new_node)
			return (1);
		if (!*stack_a)
			*stack_a = new_node;
		else
			tail->next = new_node;
		tail = new_node;
		++i;
	}
	return (0);
}

void	ft_stack_free(t_stack *stack_a)
{
	t_stack	*temp;

	while (stack_a)
	{
		temp = stack_a->next;
		free(stack_a);
		stack_a = temp;
	}
}
