/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_normal.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 11:22:18 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/27 06:43:18 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static int	is_valid_env_entry(char *env)
{
	char	*equal_pos;
	size_t	key_len;

	equal_pos = ft_strchr(env, '=');
	if (!equal_pos)
		return (0);
	key_len = equal_pos - env;
	if (ft_strncmp(env, "OLDPWD", 6) == 0 && key_len == 6)
		return (0);
	return (1);
}

static t_env	*create_and_append(t_env **head, t_env **last, char *env)
{
	t_env	*new_node;
	char	*equal_pos;
	size_t	key_len;

	equal_pos = ft_strchr(env, '=');
	key_len = equal_pos - env;
	new_node = malloc(sizeof(t_env));
	if (!new_node)
		return (NULL);
	new_node->key = ft_strndup(env, key_len);
	new_node->value = ft_strdup(equal_pos + 1);
	new_node->flag = 0;
	new_node->next = NULL;
	if (!(*head))
		*head = new_node;
	else
		(*last)->next = new_node;
	*last = new_node;
	return (new_node);
}

static void	add_oldpwd_node(t_env **head, t_env **last)
{
	t_env	*new_node;

	new_node = create_env_node("OLDPWD", NULL, 0);
	if (!new_node)
		return ;
	if (!(*head))
		*head = new_node;
	else
		(*last)->next = new_node;
	*last = new_node;
}

t_env	*create_normal_enverment(char **envp)
{
	t_env	*head;
	t_env	*last;
	char	*cwd;

	head = NULL;
	last = NULL;
	while (*envp)
	{
		if (is_valid_env_entry(*envp))
		{
			if (!create_and_append(&head, &last, *envp))
				return (NULL);
		}
		envp++;
	}
	add_oldpwd_node(&head, &last);
	cwd = getcwd(NULL, 0);
	if (cwd)
	{
		update_pwd_cpy(cwd);
		free(cwd);
	}
	return (head);
}
