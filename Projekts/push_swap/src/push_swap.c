/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 09:29:47 by reriebsc          #+#    #+#             */
/*   Updated: 2025/05/17 11:42:43 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	ft_chunk_sort(t_stack **a_stack, t_stack **b_stack)
{
	ft_stack_indexing(a_stack);
	ft_b_stack_push(a_stack, b_stack);
	ft_back_push(a_stack, b_stack);
}

void	ft_sorting(t_stack **a_stack, t_stack **b_stack)
{
	int	size;

	if (ft_check_sorted(*a_stack))
		return ;
	size = ft_stack_size(*a_stack);
	if (size > 5)
		ft_chunk_sort(a_stack, b_stack);
	else if (size <= 5)
	{
		if (size == 2)
			ft_two_sort(a_stack);
		if (size == 3)
			ft_three_sort(a_stack);
		if (size == 4)
			ft_four_sort(a_stack, b_stack);
		if (size == 5)
			ft_five_sort(a_stack, b_stack);
	}
}

int	main(int ac, char **av)
{
	t_stack	*a_stack;
	t_stack	*b_stack;
	char	**tokens;

	a_stack = NULL;
	b_stack = NULL;
	if (ac < 2 || !av[1][0])
		return (0);
	if (ac == 2)
		tokens = ft_split(av[1], ' ');
	else
		tokens = av + 1;
	if (ft_parser(ac, tokens, &a_stack) == 1)
	{
		ft_putstr_fd("Error\n", STDERR_FILENO);
		return (ft_stack_free(a_stack), 1);
	}
	else
		ft_sorting(&a_stack, &b_stack);
}
