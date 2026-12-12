/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_builtings.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 12:29:18 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/26 18:55:46 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	execute_builting(t_tok_info *info, t_tree *node)
{
	int	status;

	status = 0;
	if (ft_strcmp(node->argument[0], "pwd") == 0)
		status = pwd();
	else if (ft_strcmp(node->argument[0], "echo") == 0)
		status = echo(node->argument, info);
	else if (ft_strcmp(node->argument[0], "env") == 0)
		status = env(info->env_l);
	else if (ft_strcmp(node->argument[0], "cd") == 0)
	{
		status = cd(node->argument[1], info->env_l, info);
	}
	else if (ft_strcmp(node->argument[0], "unset") == 0)
		status = unset(info);
	else if (ft_strcmp(node->argument[0], "exit") == 0)
		status = ft_exit(node->argument);
	else if (ft_strcmp(node->argument[0], "export") == 0)
	{
		if (!node->argument[1])
			status = export(info->env_l);
		else
			status = ft_export(info, node);
	}
	return (status);
}
