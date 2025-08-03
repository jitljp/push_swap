/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_stack.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mjeremy <mjeremy@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/28 15:29:09 by mjeremy           #+#    #+#             */
/*   Updated: 2025/07/01 16:42:24 by mjeremy          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

/*
Converts a string to a long integer.

Skips leading whitespace, handles optional '+' or '-' signs,
and accumulates digit characters into a long value.
Used for safe conversion before checking int overflow.
*/
static long	ft_atol(const char *s)
{
	long	result;
	int		sign;
	int		i;

	result = 0;
	sign = 1;
	i = 0;
	while (s[i] == ' ' || (s[i] >= 9 && s[i] <= 13))
		i++;
	if (s[i] == '-' || s[i] == '+')
	{
		if (s[i] == '-')
			sign = -1;
		i++;
	}
	while (ft_isdigit(s[i]))
	{
		result = result * 10 + (s[i] - '0');
		i++;
	}
	return (result * sign);
}

/*
Appends a new node with the given number to the end of the stack.

Allocates a new node, initializes it with the value,
and links it to the last node in the doubly linked list.
If the stack is empty, it becomes the first node.
*/
static void	append_node(t_node **stack, int n)
{
	t_node	*new_node;
	t_node	*last_node;

	if (!stack)
		return ;
	new_node = malloc(sizeof(t_node));
	if (!new_node)
		return ;
	new_node->next = NULL;
	new_node->nbr = n;
	if (!(*stack))
	{
		*stack = new_node;
		new_node->prev = NULL;
	}
	else
	{
		last_node = find_last(*stack);
		last_node->next = new_node;
		new_node->prev = last_node;
	}
}

/*
Initializes stack A from the input string array.

Validates each input: checks syntax, integer range, and duplicates.
If valid, converts each string to int and appends it to stack A.
If any check fails, frees stack A and exits.
*/
void	init_stack_a(t_node **a, char **input)
{
	long	n;
	int		i;

	i = 0;
	while (input[i])
	{
		if (syntax_error(input[i]))
			free_errors(a);
		n = ft_atol(input[i]);
		if (n > INT_MAX || n < INT_MIN)
			free_errors(a);
		if (duplicate_check(*a, (int)n))
			free_errors(a);
		append_node(a, (int)n);
		i++;
	}
}

/*
Returns a pointer to the node marked as 'cheapest'.

Traverses the stack until it finds the node with the
'cheapest' flag set. Returns NULL if no such node exists.
Assumes only one node is marked at a time.
*/
t_node	*get_cheapest(t_node *stack)
{
	if (!stack)
		return (NULL);
	while (stack)
	{
		if (stack->cheapest)
			return (stack);
		stack = stack->next;
	}
	return (NULL);
}

/*
Rotates the given stack to bring a specific node to the top.

Uses the shortest path by checking whether the target node is
above or below the median. Applies either rotate or reverse rotate
functions based on the stack name ('a' or 'b').
*/
void	push_prep(t_node **stack, t_node *top_node, char stack_name)
{
	while (*stack != top_node)
	{
		if (stack_name == 'a')
		{
			if (top_node->above_median)
				ra(stack);
			else
				rra(stack);
		}
		else if (stack_name == 'b')
		{
			if (top_node->above_median)
				rb(stack);
			else
				rrb(stack);
		}
	}
}
