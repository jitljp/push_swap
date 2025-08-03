/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mjeremy <mjeremy@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/28 12:22:48 by mjeremy           #+#    #+#             */
/*   Updated: 2025/07/03 11:28:56 by mjeremy          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdbool.h>
# include <limits.h>
# include "../libft/includes/libft.h"
# include "../libft/includes/ft_printf.h"

typedef struct s_node
{
	int					nbr;
	int					index;
	int					push_cost;
	bool				above_median;
	bool				cheapest;
	struct s_node		*target_node;
	struct s_node		*next;
	struct s_node		*prev;
}	t_node;

/* main.c */
void	free_split(char **split);

/* stack_utils.c */
bool	stack_sorted(t_node *stack);
int		stack_len(t_node *stack);
t_node	*find_max(t_node *stack);
t_node	*find_min(t_node *stack);
t_node	*find_last(t_node *stack);

/* sort_three.c */
void	sort_three(t_node **a);

/* sort.c */
void	sort_stacks(t_node **a, t_node **b);

/* init_stack.c */
void	init_stack_a(t_node **a, char **input);
void	push_prep(t_node **stack, t_node *top_node, char stack_name);

/* init_a.c */
void	current_index(t_node *stack);
void	set_cheapest(t_node *stack);
void	init_nodes_a(t_node *a, t_node *b);

/* init_b.c */
void	init_nodes_b(t_node *a, t_node *b);

/* error_handling.c */
int		syntax_error(char *str_n);
int		duplicate_check(t_node *a, int n);
void	free_stack(t_node **stack);
void	free_errors(t_node **a);

/* commands/swap.c */
void	sa(t_node **a);
void	sb(t_node **b);
void	ss(t_node **a, t_node **b);

/* commands/rotate.c */
void	ra(t_node **a);
void	rb(t_node **b);
void	rr(t_node **a, t_node **b);

/* commands/rev_rotate.c */
void	rra(t_node **a);
void	rrb(t_node **b);
void	rrr(t_node **a, t_node **b);

/* commands/push.c */
void	pa(t_node **a, t_node **b);
void	pb(t_node **a, t_node **b);

t_node	*get_cheapest(t_node *stack);

#endif
