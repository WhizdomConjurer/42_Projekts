/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 09:59:10 by reriebsc          #+#    #+#             */
/*   Updated: 2025/05/17 14:41:53 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	ft_rotate(t_stack **stack)
{
	t_stack	*first;
	t_stack	*last;

	if (*stack == NULL || (*stack)->next == NULL)
		return ;
	first = *stack;
	last = *stack;
	while (last->next != NULL)
		last = last->next;
	*stack = first->next;
	first->next = NULL;
	last->next = first;
}

void	ft_ra(t_stack **stack_a, int x)
{
	if (x == 1)
		return (ft_rotate(stack_a), ft_putstr_fd("ra\n", 1));
	else
		ft_rotate(stack_a);
}

void	ft_rb(t_stack **stack_b, int x)
{
	if (x == 1)
		return (ft_rotate(stack_b), ft_putstr_fd("rb\n", 1));
	else
		ft_rotate(stack_b);
}

void	ft_rr(t_stack **stack_a, t_stack **stack_b, int x)
{
	if (x == 1)
	{
		ft_rotate(stack_a);
		ft_rotate(stack_b);
		ft_putstr_fd("rr\n", 1);
	}
	else
	{
		ft_rotate(stack_a);
		ft_rotate(stack_b);
	}
}
