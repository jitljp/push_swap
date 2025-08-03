/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mjeremy <mjeremy@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/28 14:28:58 by mjeremy           #+#    #+#             */
/*   Updated: 2025/07/01 16:57:55 by mjeremy          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

/*
Determines the appropriate sorting strategy based on the size of stack A.

- If stack A is already sorted, nothing is done.
- If A has 2 or 3 elements, uses simple sort functions.
- Otherwise, delegates to the full sort_stacks algorithm.
*/
static void	run_sorting(t_node **a, t_node **b)
{
	if (!stack_sorted(*a))
	{
		if (stack_len(*a) == 2)
			sa(a);
		else if (stack_len(*a) == 3)
			sort_three(a);
		else
			sort_stacks(a, b);
	}
}

/*
Frees a null-terminated array of strings (e.g., from ft_split).

Iterates through each string and frees it, then frees the array itself.
Used to clean up input when arguments are passed as a single string.
*/
void	free_split(char **split)
{
	int	i;

	i = 0;
	while (split[i])
		free(split[i++]);
	free(split);
}

/*
Entry point of the program.

- Parses input either from multiple arguments or a single quoted string.
- Initializes stack A with input values.
- Runs sorting logic if needed.
- Frees all allocated memory before exiting.

Returns 1 and exits early if no valid input is provided.
*/
int	main(int argc, char **argv)
{
	t_node	*a;
	t_node	*b;
	char	**input;

	a = NULL;
	b = NULL;
	input = NULL;
	if (argc <= 1 || (argc == 2 && argv[1][0] == '\0'))
		return (0);
	if (argc == 2)
		input = ft_split(argv[1], ' ');
	else
		input = argv + 1;
	init_stack_a(&a, input);
	run_sorting(&a, &b);
	free_stack(&a);
	if (argc == 2)
		free_split(input);
	return (0);
}
