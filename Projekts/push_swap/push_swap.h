/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 09:23:48 by reriebsc          #+#    #+#             */
/*   Updated: 2025/05/21 11:01:58 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "libft_extend/libft.h"
# include <limits.h>

// ---------------------------------------------------------------
// Struct
// ---------------------------------------------------------------

typedef struct s_stack
{
	int				value;
	int				index;
	struct s_stack	*next;
}					t_stack;

// ---------------------------------------------------------------
// Operations
// ---------------------------------------------------------------

void		ft_sa(t_stack **stack_a, int x);
void		ft_sb(t_stack **stack_b, int x);
void		ft_ss(t_stack **stack_a, t_stack **stack_b, int x);
void		ft_pa(t_stack **stack_a, t_stack **stack_b, int x);
void		ft_pb(t_stack **stack_a, t_stack **stack_b, int x);
void		ft_ra(t_stack **stack_a, int x);
void		ft_rb(t_stack **stack_b, int x);
void		ft_rr(t_stack **stack_a, t_stack **stack_b, int x);
void		ft_rra(t_stack **stack_a, int x);
void		ft_rrb(t_stack **stack_b, int x);
void		ft_rrr(t_stack **stack_a, t_stack **stack_b, int x);

// ---------------------------------------------------------------
// Utils
// ---------------------------------------------------------------

long		ft_atol(const char *str);
int			ft_check_sorted(t_stack *stack);
int			ft_get_chunk_size(int size);
int			ft_stack_size(t_stack *stack);
int			ft_sqrt(int n);

// ---------------------------------------------------------------
// Parsing
// ---------------------------------------------------------------

int			ft_int_range(char **tokens);
int			ft_parser(int ac, char **tokens, t_stack **stack_a);
int			ft_duplication_in_stack(t_stack **stack);

// ---------------------------------------------------------------
// Free & Create Stack 
// ---------------------------------------------------------------

void		ft_token_free(char **tokens);
t_stack		*ft_node_create(int x);
int			ft_stack_create(char **tokens, t_stack **stack_a);
void		ft_stack_free(t_stack *stack_a);

// ---------------------------------------------------------------
// tiny sort
// ---------------------------------------------------------------
void		ft_two_sort(t_stack **a_stack);
void		ft_three_sort(t_stack **a_stack);
t_stack		*ft_get_min(t_stack *a_stack);
void		ft_four_sort(t_stack **a_stack, t_stack **b_stack);
void		ft_five_sort(t_stack **a_stack, t_stack **b_stack);

// ---------------------------------------------------------------
// chunk sort
// ---------------------------------------------------------------
void		ft_stack_indexing(t_stack **a_stack);
void		ft_b_stack_push(t_stack **a_stack, t_stack **b_stack);
int			ft_get_max_index(t_stack *b_stack);
void		ft_back_push(t_stack **a_stack, t_stack **b_stack);

// ---------------------------------------------------------------
// bonus
// ---------------------------------------------------------------
void		ft_do_operations(char *operation, t_stack **stack_a,
				t_stack **stack_b);
void		ft_operations_read(t_stack **a_stack, t_stack **b_stack);

#endif