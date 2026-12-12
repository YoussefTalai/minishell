/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchafi <bchafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 14:33:44 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/27 11:11:32 by bchafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	append_env_node(t_env **env, char *key, char *value)
{
	t_env	*new_node;
	t_env	*current;

	new_node = malloc(sizeof(t_env));
	if (!new_node)
		return ;
	new_node->key = ft_strdup(key);
	if (value)
		new_node->value = ft_strdup(value);
	else
		new_node->value = NULL;
	new_node->flag = 0;
	new_node->next = NULL;
	if (!*env)
	{
		*env = new_node;
		return ;
	}
	current = *env;
	while (current->next)
		current = current->next;
	current->next = new_node;
}

int	handle_export_append(char *arg, t_env *env, t_tok_info *info)
{
	char	*plus_equal;
	int		key_len;
	char	*key;
	char	*value;
	char	*new_val;

	plus_equal = ft_strnstr(arg, "+=", ft_strlen(arg));
	key_len = plus_equal - arg;
	key = gc_strndup(arg, key_len, info->gc);
	value = gc_strdup(arg + key_len + 2, info->gc);
	if (!is_valid_identifier(key))
	{
		printf("Minishell: export: `%s': not a valid identifier\n", arg);
		return (update_export_flag(1), 1);
	}
	if (get_env_value(env, key))
	{
		new_val = join_g(get_env_value(env, key), value, info->gc);
		update_env_value(env, key, new_val);
	}
	else if (check_if_key_exists(env, key) == 0)
		append_env_node(&env, key, value);
	else
		update_env_value(env, key, value);
	return (0);
}

int	handle_export_assign(char *arg, t_env *env, t_tok_info *info)
{
	char	*equal_sign;
	int		key_len;
	char	*key;
	char	*value;

	equal_sign = ft_strchr(arg, '=');
	key_len = equal_sign - arg;
	key = gc_strndup(arg, key_len, info->gc);
	value = gc_strdup(equal_sign + 1, info->gc);
	if (!is_valid_identifier(key))
	{
		printf("Minishell: export: `%s': not a valid identifier\n", arg);
		update_export_flag(1);
		return (1);
	}
	if (check_if_key_exists(env, key))
		update_env_value(env, key, value);
	else
		append_env_node(&env, key, value);
	return (0);
}

int	handle_export_declare(char *arg, t_env *env, t_tok_info *info)
{
	if (!is_valid_identifier(arg))
	{
		printf("Minishell: export: `%s': not a valid identifier\n", arg);
		update_export_flag(1);
		return (1);
	}
	if (check_if_key_exists(env, arg))
		return (0);
	else
		append_env_node(&env, gc_strdup(arg, info->gc), NULL);
	return (0);
}

int	handle_export_token(char *arg, t_env *env, t_tok_info *info)
{
	int	status;

	status = 0;
	if (ft_strnstr(arg, "+=", ft_strlen(arg)))
		status = handle_export_append(arg, env, info);
	else if (ft_strchr(arg, '='))
		status = handle_export_assign(arg, env, info);
	else
		status = handle_export_declare(arg, env, info);
	return (status);
}
