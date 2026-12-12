/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   update_flag.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 23:56:32 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/30 22:25:55 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	*get_fork_number(void)
{
	static int	num;

	return (&num);
}

void	increment_flag(int increment)
{
	int	*flag_value;

	flag_value = get_fork_number();
	*flag_value += increment;
}

void	reset_flag(void)
{
	int	*flag_value;

	flag_value = get_fork_number();
	*flag_value = 0;
}

int	count_fork_in_tree(t_tree *node, t_tok_info *info)
{
	int	count;

	if (!node)
		return (0);
	count = 0;
	if (node->type == PIPE)
	{
		count += 2;
		increment_flag(2);
	}
	else if (node->type == CMD && is_builtin(node->argument[0], info) == 0)
	{
		count += 1;
		increment_flag(1);
	}
	count += count_fork_in_tree(node->left, info);
	count += count_fork_in_tree(node->right, info);
	return (count);
}

int	get_forkmax(int need)
{
	int		i;
	pid_t	pid;

	i = 0;
	while (i <= need)
	{
		pid = fork();
		if (pid < 0)
			break ;
		if (pid == 0)
			exit(0);
		i++;
	}
	while (wait(NULL) > 0)
		;
	if (need > i)
		return (-1);
	return (i);
}
