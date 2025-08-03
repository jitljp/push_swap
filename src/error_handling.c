/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_handling.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mjeremy <mjeremy@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/28 15:45:59 by mjeremy           #+#    #+#             */
/*   Updated: 2025/07/01 16:48:49 by mjeremy          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

/*
Checks if the given string is a valid integer format.

A valid format:
- may start with '+' or '-' followed by at least one digit,
- must contain only numeric digits after the optional sign.

Returns 1 if there is a syntax error (invalid format),
or 0 if the string is valid.
Examples of valid: "42", "-7", "+123"
Examples of invalid: "", "+", "--3", "4a", " 42"
*/
int	syntax_error(char *str_n)
{
	int	i;

	if (!str_n || !*str_n)
		return (1);
	i = 0;
	if (str_n[i] == '+' || str_n[i] == '-')
	{
		if (!ft_isdigit(str_n[i + 1]))
			return (1);
		i++;
	}
	while (str_n[i])
	{
		if (!ft_isdigit(str_n[i]))
			return (1);
		i++;
	}
	return (0);
}

/*
Checks whether the given number already exists in the stack.

Traverses the linked list from the head and compares each node's value
to the given number. Returns 1 if a duplicate is found, or 0 if not.

Used to ensure no duplicate values are added to the stack.
*/
int	duplicate_check(t_node *a, int n)
{
	if (!a)
		return (0);
	while (a)
	{
		if (a->nbr == n)
			return (1);
		a = a->next;
	}
	return (0);
}

/*
Frees all nodes in the given stack.

Traverses the linked list, freeing each node to release memory.
After all nodes are freed, sets the original stack pointer to NULL
to prevent dangling references.
*/
void	free_stack(t_node **stack)
{
	t_node	*tmp;
	t_node	*current;

	if (!stack)
		return ;
	current = *stack;
	while (current)
	{
		tmp = current->next;
		free(current);
		current = tmp;
	}
	*stack = NULL;
}

/*
Frees the stack and exits the program with an error message.

Used when an unrecoverable error occurs (e.g., invalid input or duplicate).
Ensures all allocated memory is released before printing "Error"
and terminating the program with a non-zero status.
*/
void	free_errors(t_node **a)
{
	free_stack(a);
	write(2, "Error\n", 6);
	exit(1);
}
