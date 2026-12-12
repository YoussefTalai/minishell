/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 15:02:09 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/26 06:59:56 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static void	print_unset_error(char *key)
{
	ft_putstr_fd("Minishell: unset: `", 2);
	ft_putstr_fd(key, 2);
	ft_putstr_fd("':  not a valid identifier\n", 2);
	update_status(1);
}

static void	mark_env_as_unset(t_env *env_list, char *key)
{
	t_env	*tmp;

	tmp = env_list;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, key) == 0 && tmp->flag == 0)
		{
			tmp->flag = 1;
			if (tmp->value)
				free(tmp->value);
			tmp->value = NULL;
			break ;
		}
		tmp = tmp->next;
	}
}

int	unset(t_tok_info *info)
{
	char	*key;
	int		flag;

	flag = 0;
	if (!info || !info->tree || !info->tree->argument)
		return (1);
	info->i = 1;
	while (info->tree->argument[info->i])
	{
		key = info->tree->argument[info->i];
		if (!is_valid_identifier(key))
		{
			print_unset_error(key);
			info->i++;
			flag = 1;
			continue ;
		}
		mark_env_as_unset(info->env_l, key);
		info->i++;
	}
	if (flag)
		return (1);
	return (0);
}
