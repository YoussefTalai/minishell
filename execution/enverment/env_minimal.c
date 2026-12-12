/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_minimal.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 10:51:28 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/27 06:44:07 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

t_env	*create_env_node(char *key, char *value, int hiden)
{
	t_env	*node;

	if (!key)
		return (NULL);
	node = malloc(sizeof(t_env));
	if (!node)
		return (NULL);
	node->key = ft_strdup(key);
	node->value = ft_strdup(value);
	node->flag = 0;
	node->hiden = hiden;
	node->next = NULL;
	return (node);
}

static void	add_default_env_vars(t_env **node)
{
	(*node)->next = create_env_node("SHLVL", "1", 0);
	*node = (*node)->next;
	(*node)->next = create_env_node("OLDPWD", NULL, 0);
	*node = (*node)->next;
	(*node)->next = create_env_node("_", "/usr/bin/env", 0);
	*node = (*node)->next;
	(*node)->next = create_env_node("PATH",
			"/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin", 2);
	*node = (*node)->next;
}

static void	handle_cwd_env(char *cwd)
{
	update_pwd_cpy(cwd);
	free(cwd);
}

t_env	*create_minimal_enverment(void)
{
	t_env	*head;
	t_env	*node;
	char	*cwd;

	head = NULL;
	node = NULL;
	cwd = getcwd(NULL, 0);
	if (cwd)
	{
		node = create_env_node("PWD", cwd, 0);
		head = node;
	}
	add_default_env_vars(&node);
	if (cwd)
		handle_cwd_env(cwd);
	return (head);
}
