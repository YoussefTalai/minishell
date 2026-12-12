/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 14:01:39 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/26 07:13:31 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	is_path(char *cmd)
{
	int	flag;
	int	i;

	if (!cmd)
		return (0);
	flag = 0;
	i = 0;
	while (cmd[i])
	{
		if (cmd[i] == '/')
		{
			flag = 1;
			break ;
		}
		i++;
	}
	if (flag)
	{
		if (access(cmd, F_OK) == 0)
			return (1);
	}
	return (0);
}

char	**get_path(t_env *my_env, t_tok_info *info)
{
	my_env = my_env->next;
	while (my_env)
	{
		if (ft_strcmp(my_env->key, "PATH") == 0)
			return (gc_split(my_env->value, ':', info->gc));
		my_env = my_env->next;
	}
	return (NULL);
}

char	*check_path(char **str, char *cmd, t_tok_info *info)
{
	struct stat	sb;
	int			i;
	char		*path;
	char		*full_path;

	i = 0;
	if (ft_strcmp(cmd, ".") == 0 || ft_strcmp(cmd, "..") == 0
		|| ft_strcmp(cmd, "./") == 0)
		return (NULL);
	if (is_path(cmd) == 1 && !(stat(cmd, &sb) == 0 && S_ISDIR(sb.st_mode)))
		return (cmd);
	while (str && str[i])
	{
		path = join_g(str[i], "/", info->gc);
		full_path = join_g(path, cmd, info->gc);
		if (access(full_path, F_OK) == 0)
			return (full_path);
		i++;
	}
	return (NULL);
}

int	token_list_size(t_token *token)
{
	int	size;

	size = 0;
	while (token)
	{
		size++;
		token = token->next;
	}
	return (size);
}
