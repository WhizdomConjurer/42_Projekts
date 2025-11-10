/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 09:31:39 by reriebsc          #+#    #+#             */
/*   Updated: 2025/05/21 10:48:27 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	ft_swap(t_stack **stack)
{
	t_stack	*x_1;
	t_stack	*x_2;

	if (*stack == NULL || (*stack)->next == NULL)
		return ;
	x_1 = *stack;
	x_2 = (*stack)->next;
	x_1->next = x_2->next;
	x_2->next = x_1;
	*stack = x_2;
}

void	ft_sa(t_stack **stack_a, int x)
{
	if (x == 1)
		return (ft_swap(stack_a), ft_putstr_fd("sa\n", 1));
	else
		ft_swap(stack_a);
}

void	ft_sb(t_stack **stack_b, int x)
{
	if (x == 1)
		return (ft_swap(stack_b), ft_putstr_fd("sb\n", 1));
	else
		ft_swap(stack_b);
}

void	ft_ss(t_stack **stack_a, t_stack **stack_b, int x)
{
	if (x == 1)
	{
		ft_swap(stack_a);
		ft_swap(stack_b);
		ft_putstr_fd("ss\n", 1);
	}
	else
	{
		ft_swap(stack_a);
		ft_swap(stack_b);
	}
}
