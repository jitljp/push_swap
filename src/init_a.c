/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_a.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mjeremy <mjeremy@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/29 14:20:09 by mjeremy           #+#    #+#             */
/*   Updated: 2025/07/01 10:24:40 by mjeremy          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

/*
Assigns index and median flag to each node in the stack.

Traverses the stack and assigns a zero-based index to each node.
Also sets the above_median flag to true if the node’s index is
less than or equal to the median, false otherwise. Used to
determine rotation direction during sorting.
*/
void	current_index(t_node *stack)
{
	int	i;
	int	median;

	i = 0;
	if (!stack)
		return ;
	median = stack_len(stack) / 2;
	while (stack)
	{
		stack->index = i;
		if (i <= median)
			stack->above_median = true;
		else
			stack->above_median = false;
		stack = stack->next;
		i++;
	}
}

/*
Sets the target node in stack B for each node in stack A.

For each node in A, finds the node in B with the largest value
that is still smaller than the A node’s value. This target is where
the A node should be inserted to maintain sorted order in B.
If no such node exists (i.e., all B values are larger),
the target is set to the maximum node in B.
*/
static void	set_target_a(t_node *a, t_node *b)
{
	t_node	*current_b;
	t_node	*target_node;
	long	best_match_index;

	while (a)
	{
		best_match_index = LONG_MIN;
		current_b = b;
		while (current_b)
		{
			if (current_b->nbr < a->nbr
				&& current_b->nbr > best_match_index)
			{
				best_match_index = current_b->nbr;
				target_node = current_b;
			}
			current_b = current_b->next;
		}
		if (best_match_index == LONG_MIN)
			a->target_node = find_max(b);
		else
			a->target_node = target_node;
		a = a->next;
	}
}

/*
Calculates the total cost to move each node from stack A to stack B.

For each node in A:
- Computes the number of operations needed to bring it to the top of A,
  using either ra or rra based on its position relative to the median.
- Adds the number of operations needed to bring its target node in B
  to the top of B, using either rb or rrb.
The total is stored in a->push_cost and used to find the cheapest move.
*/
static void	cost_analysis_a(t_node *a, t_node *b)
{
	int	len_a;
	int	len_b;

	len_a = stack_len(a);
	len_b = stack_len(b);
	while (a)
	{
		a->push_cost = a ->index;
		if (!(a->above_median))
			a->push_cost = len_a - (a->index);
		if (a->target_node->above_median)
			a->push_cost += a->target_node->index;
		else
			a->push_cost += len_b - (a->target_node->index);
		a = a->next;
	}
}

void	set_cheapest(t_node *stack)
{
	long	cheapest_cost;
	t_node	*cheapest_node;

	if (!stack)
		return ;
	cheapest_cost = LONG_MAX;
	while (stack)
	{
		if (stack->push_cost < cheapest_cost)
		{
			cheapest_cost = stack->push_cost;
			cheapest_node = stack;
		}
		stack = stack->next;
	}
	cheapest_node->cheapest = true;
}

/*
Initializes metadata for all nodes in stack A.

Calls helper functions to:
- assign indexes and median flags to both stacks,
- set the correct target position in stack B for each node in A,
- calculate the move cost for each node in A,
- and mark the cheapest node to move.

Prepares stack A for optimal push operation to B.
*/
void	init_nodes_a(t_node *a, t_node *b)
{
	current_index(a);
	current_index(b);
	set_target_a(a, b);
	cost_analysis_a(a, b);
	set_cheapest(a);
}
