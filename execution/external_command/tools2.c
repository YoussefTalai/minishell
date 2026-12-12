/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchafi <bchafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 12:26:08 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/27 10:09:08 by bchafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	sep_exist(char *str, char c)
{
	int	i;

	if (!str)
		return (0);
	i = 0;
	while (str[i])
	{
		if (str[i] == c)
			return (1);
		i++;
	}
	return (0);
}

int	start_with(char *cmd)
{
	return (ft_strcmp(cmd, "/") == 0
		|| ft_strcmp(cmd, "./") == 0
		|| ft_strcmp(cmd, "../") == 0);
}

int	list_length(t_env *env_l)
{
	int	i;

	i = 0;
	while (env_l)
	{
		i++;
		env_l = env_l->next;
	}
	return (i);
}

int	is_builtin(char *cmd, t_tok_info *info)
{
	char	*cmd1;

	if (!cmd)
		return (0);
	cmd1 = strtolower(cmd, info);
	return (ft_strcmp(cmd1, "pwd") == 0
		|| ft_strcmp(cmd1, "echo") == 0
		|| ft_strcmp(cmd1, "env") == 0
		|| ft_strcmp(cmd, "cd") == 0
		|| ft_strcmp(cmd, "unset") == 0
		|| ft_strcmp(cmd, "exit") == 0
		|| ft_strcmp(cmd, "export") == 0);
}

char	*strtolower(char *str, t_tok_info *info)
{
	int		i;
	char	*lower_str;

	if (!str)
		return (NULL);
	lower_str = gc_malloc(ft_strlen(str) + 1, info->gc);
	if (!lower_str)
		return (NULL);
	i = 0;
	while (str[i])
	{
		if (str[i] >= 'A' && str[i] <= 'Z')
			lower_str[i] = str[i] + 32;
		else
			lower_str[i] = str[i];
		i++;
	}
	lower_str[i] = '\0';
	return (lower_str);
}
