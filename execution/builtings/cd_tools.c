/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_tools.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchafi <bchafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 16:23:51 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/25 22:42:40 by bchafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static void	process_path_parts(char **parts, char **stack,
		int *top, t_tok_info *info)
{
	int	i;

	i = 0;
	while (parts[i])
	{
		if (ft_strcmp(parts[i], "..") == 0)
		{
			if (*top > 0)
				(*top)--;
		}
		else if (ft_strcmp(parts[i], ".") != 0 && ft_strlen(parts[i]) > 0)
			stack[(*top)++] = gc_strdup(parts[i], info->gc);
		i++;
	}
}

static char	*build_normalized_path(char **stack, int top, t_tok_info *info)
{
	char	*normalized;
	char	*tmp;
	int		i;

	normalized = gc_strdup("/", info->gc);
	i = 0;
	while (i < top)
	{
		tmp = join_g(normalized, stack[i], info->gc);
		normalized = join_g(tmp, "/", info->gc);
		i++;
	}
	if (ft_strlen(normalized) > 1
		&& normalized[ft_strlen(normalized) - 1] == '/')
		normalized[ft_strlen(normalized) - 1] = '\0';
	return (normalized);
}

char	*normalize_path(t_tok_info *info, char *path)
{
	char	**parts;
	char	**stack;
	int		top;

	parts = gc_split(path, '/', info->gc);
	stack = gc_malloc(sizeof(char *) * (count_parts(parts) + 1), info->gc);
	if (!stack)
		return (NULL);
	top = 0;
	process_path_parts(parts, stack, &top, info);
	return (build_normalized_path(stack, top, info));
}

char	*change_to_absolute_path(t_tok_info *info, char *path)
{
	char	*cwd;
	char	*abs_path;
	char	*final;
	char	*normalized;

	cwd = get_pwd_cpy_value();
	if (!path || !*path)
		return (gc_strdup(cwd, info->gc));
	if (path[0] == '/')
		return (gc_strdup(path, info->gc));
	abs_path = join_g(cwd, "/", info->gc);
	final = join_g(abs_path, path, info->gc);
	normalized = normalize_path(info, final);
	return (normalized);
}

int	cd_home(t_env *env)
{
	char	*home;

	home = get_env_value(env, "HOME");
	if (!home)
	{
		write(2, "cd: HOME not set\n", 18);
		return (1);
	}
	if (chdir(home) != 0)
	{
		ft_perror("cd");
		return (1);
	}
	else
		update_pwd_cpy(home);
	return (0);
}
