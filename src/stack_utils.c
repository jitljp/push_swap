/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mjeremy <mjeremy@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/29 13:58:53 by mjeremy           #+#    #+#             */
/*   Updated: 2025/07/01 13:13:41 by mjeremy          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

/*
Checks if the stack is sorted in ascending order.

Traverses the stack and compares each node's value to the next.
Returns true if all values are in order or the stack is empty,
otherwise returns false at the first out-of-order pair.
*/
bool	stack_sorted(t_node *stack)
{
	if (!stack)
		return (1);
	while (stack->next)
	{
		if (stack->nbr > stack->next->nbr)
			return (false);
		stack = stack->next;
	}
	return (true);
}

/*
Returns the number of nodes in the stack.

Traverses the entire linked list and counts each node.
Returns 0 if the stack is empty.
*/
int	stack_len(t_node *stack)
{
	int	count;

	if (!stack)
		return (0);
	count = 0;
	while (stack)
	{
		stack = stack->next;
		count++;
	}
	return (count);
}

/*
Finds and returns the node with the highest value in the stack.

Traverses the entire linked list, comparing each node's value.
Tracks the largest value found and returns a pointer to that node.
Returns NULL if the stack is empty.
*/
t_node	*find_max(t_node *stack)
{
	long	max;
	t_node	*max_node;

	if (!stack)
		return (NULL);
	max = LONG_MIN;
	while (stack)
	{
		if (stack->nbr > max)
		{
			max = stack->nbr;
			max_node = stack;
		}
		stack = stack->next;
	}
	return (max_node);
}

/*
Finds and returns the node with the smallest value in the stack.

Traverses the entire linked list and compares each node's value.
Keeps track of the smallest value found and returns a pointer
to the corresponding node. Returns NULL if the stack is empty.
*/
t_node	*find_min(t_node *stack)
{
	long	min;
	t_node	*min_node;

	if (!stack)
		return (NULL);
	min = LONG_MAX;
	while (stack)
	{
		if (stack->nbr < min)
		{
			min = stack->nbr;
			min_node = stack;
		}
		stack = stack->next;
	}
	return (min_node);
}

/*
Finds and returns the last node in the stack.

Traverses the entire linked list until it reaches the last node
(where next is NULL). Returns NULL if the stack is empty.
*/
t_node	*find_last(t_node *stack)
{
	if (!stack)
		return (NULL);
	while (stack->next)
		stack = stack->next;
	return (stack);
}
