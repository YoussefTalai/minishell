/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   excute_command.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 12:58:36 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/30 16:15:48 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static char	*build_env_string(t_env *env_l, t_tok_info *info)
{
	int		key_len;
	int		value_len;
	int		total_len;
	char	*env_str;

	key_len = ft_strlen(env_l->key);
	if (env_l->value)
		value_len = ft_strlen(env_l->value);
	else
		value_len = 0;
	total_len = key_len + 1 + value_len + 1;
	env_str = gc_malloc(total_len, info->gc);
	if (!env_str)
		return (NULL);
	ft_strcpy(env_str, env_l->key);
	env_str[key_len] = '=';
	if (env_l->value)
		ft_strcpy(env_str + key_len + 1, env_l->value);
	else
		env_str[key_len + 1] = '\0';
	return (env_str);
}

char	**env_list_to_array(t_env *env_l, t_tok_info *info)
{
	int		i;
	char	**env_array;
	char	*env_str;

	i = 0;
	env_array = gc_malloc(sizeof(char *) * (list_length(env_l) + 1), info->gc);
	if (!env_array)
		return (NULL);
	while (env_l)
	{
		env_str = build_env_string(env_l, info);
		if (!env_str)
			return (NULL);
		env_array[i++] = env_str;
		env_l = env_l->next;
	}
	env_array[i] = NULL;
	return (env_array);
}

static int	validate_and_expand(t_tok_info *info, t_tree *node)
{
	(void)info;
	if (!node || !node->argument || !node->argument[0])
		return (0);
	node->argument = expanding(info, node->argument);
	if (!node->argument || !node->argument[0])
		return (0);
	if (!node->argument[0][0])
	{
		write_error(node->argument[0], "command not found");
		return (127);
	}
	return (-1);
}

int	execute_command(t_tok_info *info, t_tree *node)
{
	int		status;
	char	**expanded_args;
	char	**old_args;
	int		check;

	status = 1;
	check = validate_and_expand(info, node);
	if (check != -1)
		return (check);
	expanded_args = get_expanded_args(node, info);
	old_args = node->argument;
	node->argument = expanded_args;
	if (is_builtin(node->argument[0], info))
		status = execute_builting(info, node);
	else
		status = execute_external(info, node);
	node->argument = old_args;
	return (status);
}

char	**get_expanded_args(t_tree *node, t_tok_info *info)
{
	char	**args;

	if (!has_wildcard(node->argument))
		return (node->argument);
	args = expand_arguments(node->argument, info);
	return (clean_args(args, info));
}
