/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchafi <bchafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 14:50:23 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/25 22:42:40 by bchafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

char	*get_old_pwd(t_env *env, char *str)
{
	t_env	*tmp;

	tmp = env;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, str) == 0)
			return (tmp->value);
		tmp = tmp->next;
	}
	return (NULL);
}

long	ft_atol(char *str)
{
	int		i;
	int		sign;
	long	result;

	i = 0;
	sign = 1;
	result = 0;
	while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		else
			sign = 1;
		i++;
	}
	while (str[i] && str[i] >= '0' && str[i] <= '9')
	{
		result = result * 10 + (str[i] - '0');
		i++;
	}
	return (sign * result);
}

int	check_if_key_exists(t_env *env, char *key)
{
	t_env	*tmp;

	tmp = env;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, key) == 0 && tmp->flag == 0)
		{
			if (tmp->hiden == 2)
				tmp->hiden = 0;
			return (1);
		}
		tmp = tmp->next;
	}
	return (0);
}

char	*ft_strjoin_path(char *s1, char *s2, t_tok_info *info)
{
	char	*tmp1;

	if (!s2)
		return (gc_strdup(s1, info->gc));
	if (s1[ft_strlen(s1) - 1] != '/')
	{
		tmp1 = join_g(s1, "/", info->gc);
		if (!tmp1)
			return (NULL);
		s1 = tmp1;
	}
	return (join_g(s1, s2, info->gc));
}

void	handle_pwd_error(char *path, t_tok_info *info)
{
	if (errno == EACCES)
		write(2, "cd: error retrieving current directory: getcwd: cannot "
			"access parent directories: Permission denied\n", 101);
	else if (errno == ENOENT)
		write(2, "cd: error retrieving current directory: getcwd: cannot "
			"access parent directories: No such file or directory\n", 109);
	else
		perror("cd");
	update_pwd_cpy(ft_strjoin_path(get_pwd_cpy_value(), path, info));
}
