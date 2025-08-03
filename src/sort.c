/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mjeremy <mjeremy@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/29 14:06:27 by mjeremy           #+#    #+#             */
/*   Updated: 2025/07/01 16:45:32 by mjeremy          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

/*
Rotates both stacks A and B simultaneously in the same direction
until either the node to push (in A) or its target node (in B)
reaches the top of its stack.

Uses rr for upward rotation if rev is false,
or rrr for reverse rotation if rev is true.

Afterward, updates the indexes and median flags.
*/
static void	double_rotate(t_node **a, t_node **b, t_node *cheapest, bool rev)
{
	while (*a != cheapest && *b != cheapest->target_node)
	{
		if (rev)
			rrr(a, b);
		else
			rr(a, b);
	}
	current_index(*a);
	current_index(*b);
}

/*
Finds the cheapest node in stack A to push to stack B.

If both the node and its target are in the same half of their
respective stacks (top or bottom), rotates both simultaneously
to reduce move count. Then rotates each stack individually
as needed to finalize alignment and performs the push.
*/
static void	push_a_to_b(t_node **a, t_node **b)
{
	t_node	*cheapest_node;

	cheapest_node = get_cheapest(*a);
	if (cheapest_node->above_median
		&& cheapest_node->target_node->above_median)
		double_rotate(a, b, cheapest_node, false);
	else if (!cheapest_node->above_median
		&& !cheapest_node->target_node->above_median)
		double_rotate(a, b, cheapest_node, true);
	push_prep(a, cheapest_node, 'a');
	push_prep(b, cheapest_node->target_node, 'b');
	pb(b, a);
}

static void	push_b_to_a(t_node **a, t_node **b)
{
	push_prep(a, (*b)->target_node, 'a');
	pa(a, b);
}

/*
Rotates stack A until the node with the smallest value is on top.

Uses ra or rra depending on whether the minimum node is in the
top or bottom half of the stack, as indicated by above_median.
This prepares the stack for final sorted output after all values
have been moved back from stack B to stack A.
*/
static void	min_to_top(t_node **a)
{
	t_node	*min_node;

	min_node = find_min(*a);
	while ((*a)->nbr != min_node->nbr)
	{
		if (min_node->above_median)
			ra(a);
		else
			rra(a);
	}
}

/*
Main sorting function for stacks larger than three elements.

Pushes two elements from stack A to B to reduce A to three nodes.
Sorts the remaining three nodes in A using sort_three().
Then calculates move costs and target positions to push each node
from B back into A in sorted order. Finally, rotates A to place
the smallest value at the top.
*/
void	sort_stacks(t_node **a, t_node **b)
{
	int	len_a;

	len_a = stack_len(*a);
	if (len_a-- > 3 && !stack_sorted(*a))
		pb(b, a);
	if (len_a-- > 3 && !stack_sorted(*a))
		pb(b, a);
	while (len_a-- > 3 && !stack_sorted(*a))
	{
		init_nodes_a(*a, *b);
		push_a_to_b(a, b);
	}
	sort_three(a);
	while (*b)
	{
		init_nodes_b(*a, *b);
		push_b_to_a(a, b);
	}
	current_index(*a);
	min_to_top(a);
}
