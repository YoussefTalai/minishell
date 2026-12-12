/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchafi <bchafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 14:51:05 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/24 13:56:04 by bchafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	is_valid_identifier(char *key)
{
	int	i;

	if (!key || !(key[0]))
		return (0);
	if (!(ft_isalpha(key[0]) || key[0] == '_'))
		return (0);
	i = 1;
	while (key[i])
	{
		if (!(ft_isalnum(key[i]) || key[i] == '_'))
			return (0);
		i++;
	}
	return (1);
}

void	update_env_value(t_env *env, char *key, char *value)
{
	while (env)
	{
		if (ft_strcmp(env->key, key) == 0 && env->flag == 0)
		{
			if (value)
			{
				free(env->value);
				env->value = ft_strdup(value);
			}
			else
				env->value = NULL;
			return ;
		}
		env = env->next;
	}
}

char	*get_env_value(t_env *env, char *key)
{
	t_env	*tmp;

	tmp = env;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, key) == 0 && tmp->flag == 0)
			return (tmp->value);
		tmp = tmp->next;
	}
	return (NULL);
}

int	count_parts(char **parts)
{
	int	count;

	count = 0;
	while (parts && parts[count])
		count++;
	return (count);
}
