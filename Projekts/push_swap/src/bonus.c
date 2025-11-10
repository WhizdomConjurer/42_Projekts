/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bonus.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 20:26:06 by reriebsc          #+#    #+#             */
/*   Updated: 2025/05/21 10:48:17 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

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
	ft_operations_read(&a_stack, &b_stack);
	if (ft_check_sorted(a_stack) == 1)
		ft_putstr_fd("OK\n", 1);
	else if (ft_check_sorted(a_stack) == 0)
		ft_putstr_fd("KO\n", 1);
	return (ft_stack_free(a_stack), 0);
}

void	ft_operations_read(t_stack **a_stack, t_stack **b_stack)
{
	char	*operations;

	while (1)
	{
		operations = get_next_line(0);
		if (!operations)
			return ;
		ft_do_operations(operations, a_stack, b_stack);
		free(operations);
	}
}

void	ft_do_operations(char *operation, t_stack **stack_a, t_stack **stack_b)
{
	if (ft_strncmp(operation, "pb\n", 4) == 0)
		ft_pb(stack_a, stack_b, 0);
	else if (ft_strncmp(operation, "ra\n", 4) == 0)
		ft_ra(stack_a, 0);
	else if (ft_strncmp(operation, "sa\n", 4) == 0)
		ft_sa(stack_a, 0);
	else if (ft_strncmp(operation, "sb\n", 4) == 0)
		ft_sb(stack_b, 0);
	else if (ft_strncmp(operation, "pa\n", 4) == 0)
		ft_pa(stack_a, stack_b, 0);
	else if (ft_strncmp(operation, "ss\n", 4) == 0)
		ft_ss(stack_a, stack_b, 0);
	else if (ft_strncmp(operation, "rra\n", 5) == 0)
		ft_rra(stack_a, 0);
	else if (ft_strncmp(operation, "rb\n", 4) == 0)
		ft_rb(stack_b, 0);
	else if (ft_strncmp(operation, "rrr\n", 5) == 0)
		ft_rrr(stack_a, stack_b, 0);
	else if (ft_strncmp(operation, "rr\n", 4) == 0)
		ft_rr(stack_a, stack_b, 0);
	else if (ft_strncmp(operation, "rrb\n", 5) == 0)
		ft_rrb(stack_b, 0);
	else
		exit(write(1, "Error\n", 7));
}
