/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_b.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mjeremy <mjeremy@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 11:08:31 by mjeremy           #+#    #+#             */
/*   Updated: 2025/07/01 11:33:52 by mjeremy          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

/*
For each node in stack B, finds its optimal target position in stack A.

Searches for the smallest node in A that is still larger than the current B node,
so that inserting before it maintains ascending order in A.

If no larger node is found (B node is greater than all A nodes),
sets the target as the smallest node in A (wrap-around case).
*/
static void	set_target_b(t_node *a, t_node *b)
{
	t_node	*current_a;
	t_node	*target_node;
	long	best_match;

	while (b)
	{
		best_match = LONG_MAX;
		current_a = a;
		while (current_a)
		{
			if (current_a->nbr > b->nbr
				&& current_a->nbr < best_match)
			{
				best_match = current_a->nbr;
				target_node = current_a;
			}
			current_a = current_a->next;
		}
		if (best_match == LONG_MAX)
			b->target_node = find_min(a);
		else
			b->target_node = target_node;
		b = b->next;
	}
}

/*
Initializes metadata for stack B before pushing nodes back to A.

Sets index and above_median flags for both stacks,
then assigns a target node in A for each node in B
to determine optimal insertion points.
*/
void	init_nodes_b(t_node *a, t_node *b)
{
	current_index(a);
	current_index(b);
	set_target_b(a, b);
}
