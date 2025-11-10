/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 09:49:01 by reriebsc          #+#    #+#             */
/*   Updated: 2025/05/17 14:22:10 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	ft_push(t_stack **from, t_stack **to)
{
	t_stack	*tmp;

	if (*from == NULL)
		return ;
	tmp = *from;
	*from = (*from)->next;
	tmp->next = *to;
	*to = tmp;
}

void	ft_pa(t_stack **stack_a, t_stack **stack_b, int x)
{
	if (x == 1)
		return (ft_push(stack_b, stack_a), ft_putstr_fd("pa\n", 1));
	else
		ft_push(stack_b, stack_a);
}

void	ft_pb(t_stack **stack_a, t_stack **stack_b, int x)
{
	if (x == 1)
		return (ft_push(stack_a, stack_b), ft_putstr_fd("pb\n", 1));
	else
		ft_push(stack_a, stack_b);
}
