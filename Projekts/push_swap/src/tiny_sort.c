/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tiny_sort.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 11:54:30 by reriebsc          #+#    #+#             */
/*   Updated: 2025/05/17 14:37:07 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	ft_two_sort(t_stack **a_stack)
{
	ft_sa(a_stack, 1);
}

// ---------------------------------------------------------------
// Fall 1: 2 1 3 → sa
// Fall 2: 3 2 1 → sa + rra
// Fall 3: 3 1 2 → ra
// Fall 4: 1 3 2 → sa + ra
// Fall 5: 2 3 1 → rra
// ---------------------------------------------------------------
void	ft_three_sort(t_stack **a_stack)
{
	int	first;
	int	second;
	int	third;

	first = (*a_stack)->value;
	second = (*a_stack)->next->value;
	third = (*a_stack)->next->next->value;
	if (first > second && second < third && first < third)
		ft_sa(a_stack, 1);
	else if (first > second && second > third)
		return (ft_sa(a_stack, 1), ft_rra(a_stack, 1));
	else if (first > second && second < third && first > third)
		ft_ra(a_stack, 1);
	else if (first < second && second > third && first < third)
		return (ft_sa(a_stack, 1), ft_ra(a_stack, 1));
	else if (first < second && second > third && first > third)
		ft_rra(a_stack, 1);
}

t_stack	*ft_get_min(t_stack *a_stack)
{
	t_stack	*min;

	min = a_stack;
	while (a_stack)
	{
		if (a_stack->value < min->value)
			min = a_stack;
		a_stack = a_stack->next;
	}
	return (min);
}

void	ft_four_sort(t_stack **a_stack, t_stack **b_stack)
{
	t_stack	*min;

	min = ft_get_min(*a_stack);
	while (*a_stack != min)
		ft_ra(a_stack, 1);
	ft_pb(a_stack, b_stack, 1);
	ft_three_sort(a_stack);
	ft_pa(a_stack, b_stack, 1);
}

void	ft_five_sort(t_stack **a_stack, t_stack **b_stack)
{
	t_stack	*min;

	min = ft_get_min(*a_stack);
	while (*a_stack != min)
		ft_ra(a_stack, 1);
	ft_pb(a_stack, b_stack, 1);
	ft_four_sort(a_stack, b_stack);
	ft_pa(a_stack, b_stack, 1);
}
