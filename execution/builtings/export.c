/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchafi <bchafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 14:22:52 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/27 11:12:07 by bchafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	export(t_env *env_list)
{
	t_env	*tmp;

	tmp = env_list;
	while (tmp && tmp->hiden != 2)
	{
		if (tmp->flag == 0)
		{
			if (tmp->value != NULL)
				printf("declare -x %s=\"%s\"\n", tmp->key, tmp->value);
			else
				printf("declare -x %s\n", tmp->key);
		}
		tmp = tmp->next;
	}
	return (0);
}

int	ft_export(t_tok_info *info, t_tree *node)
{
	int	status;

	status = 0;
	info->i = 1;
	while (node->argument[info->i])
	{
		status = handle_export_token(node->argument[info->i],
				info->env_l, info);
		info->i++;
	}
	if (*get_export_flag() == 1)
	{
		update_export_flag(0);
		return (1);
	}
	return (status);
}
