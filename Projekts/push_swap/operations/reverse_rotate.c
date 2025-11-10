/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 10:27:47 by reriebsc          #+#    #+#             */
/*   Updated: 2025/05/17 14:26:14 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	ft_reverse_rotate(t_stack **stack)
{
	t_stack	*prev;
	t_stack	*last;

	prev = NULL;
	last = *stack;
	if (*stack == NULL || (*stack)->next == NULL)
		return ;
	while (last->next != NULL)
	{
		prev = last;
		last = last->next;
	}
	prev->next = NULL;
	last->next = *stack;
	*stack = last;
}

void	ft_rra(t_stack **stack_a, int x)
{
	if (x == 1)
		return (ft_reverse_rotate(stack_a), ft_putstr_fd("rra\n", 1));
	else
		ft_reverse_rotate(stack_a);
}

void	ft_rrb(t_stack **stack_b, int x)
{
	if (x == 1)
		return (ft_reverse_rotate(stack_b), ft_putstr_fd("rrb\n", 1));
	else
		ft_reverse_rotate(stack_b);
}

void	ft_rrr(t_stack **stack_a, t_stack **stack_b, int x)
{
	if (x == 1)
	{
		ft_reverse_rotate(stack_a);
		ft_reverse_rotate(stack_b);
		ft_putstr_fd("rrr\n", 1);
	}
	else
	{
		ft_reverse_rotate(stack_a);
		ft_reverse_rotate(stack_b);
	}
}
