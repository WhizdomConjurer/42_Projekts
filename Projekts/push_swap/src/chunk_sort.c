/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunk_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 14:41:18 by reriebsc          #+#    #+#             */
/*   Updated: 2025/05/21 10:48:20 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	ft_stack_indexing(t_stack **a_stack)
{
	t_stack	*src;
	t_stack	*cmp;
	int		i;

	src = *a_stack;
	while (src)
	{
		i = 0;
		cmp = *a_stack;
		while (cmp)
		{
			if (src->value > cmp->value)
				++i;
			cmp = cmp->next;
		}
		src->index = i;
		i = 0;
		src = src->next;
	}
}

void	ft_b_stack_push(t_stack **a_stack, t_stack **b_stack)
{
	int	count;
	int	chunk_size;
	int	limit;

	count = 0;
	chunk_size = ft_get_chunk_size(ft_stack_size(*a_stack));
	limit = count + chunk_size;
	while (*a_stack)
	{
		if ((*a_stack)->index <= count)
		{
			ft_pb(a_stack, b_stack, 1);
			ft_rb(b_stack, 1);
			++count;
			limit = count + chunk_size;
		}
		else if ((*a_stack)->index <= limit)
		{
			ft_pb(a_stack, b_stack, 1);
			count++;
			limit = count + chunk_size;
		}
		else
			ft_ra(a_stack, 1);
	}
}

int	ft_get_max_index(t_stack *b_stack)
{
	t_stack	*tmp;
	int		max_index;
	int		max_value;
	int		i;

	max_index = 0;
	max_value = b_stack->value;
	i = 0;
	tmp = b_stack;
	while (tmp)
	{
		if (tmp->value > max_value)
		{
			max_value = tmp->value;
			max_index = i;
		}
		tmp = tmp->next;
		++i;
	}
	return (max_index);
}

void	ft_back_push(t_stack **a_stack, t_stack **b_stack)
{
	int	max_index;

	while (*b_stack)
	{
		max_index = ft_get_max_index(*b_stack);
		if (max_index <= ft_stack_size(*b_stack) / 2)
		{
			while (max_index-- > 0)
				ft_rb(b_stack, 1);
		}
		else
		{
			max_index = ft_stack_size(*b_stack) - max_index;
			while (max_index-- > 0)
				ft_rrb(b_stack, 1);
		}
		ft_pa(a_stack, b_stack, 1);
	}
}
