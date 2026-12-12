/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchafi <bchafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 16:26:11 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/25 10:57:02 by bchafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	cd(char *type, t_env *env, t_tok_info *info)
{
	char	*old_pwd;
	char	*new_pwd;
	int		success;

	old_pwd = get_env_value(env, "PWD");
	success = 0;
	if (type == NULL)
		success = cd_home(env);
	else
		success = cd_path(type, info);
	if (success == 0)
	{
		update_envo(&env, "OLDPWD", old_pwd);
		new_pwd = gc_strdup(get_pwd_cpy_value(), info->gc);
		update_envo(&env, "PWD", new_pwd);
		return (0);
	}
	return (1);
}

static int	handle_cd_double_dot_error(char *path, int *first_call)
{
	char	*cwd;

	cwd = getcwd(NULL, 0);
	if (!cwd && ft_strcmp(path, "..") == 0 && errno == ENOENT)
	{
		if (!(*first_call))
		{
			write_error("cd", "No such file or directory");
			*first_call = 1;
			free(cwd);
			return (1);
		}
	}
	free (cwd);
	return (0);
}

static int	handle_chdir_current(char *path, t_tok_info *info)
{
	char	*new_pwd;

	if (chdir(path) != 0)
	{
		perror("cd");
		return (1);
	}
	new_pwd = getcwd(NULL, 0);
	if (!new_pwd)
		handle_pwd_error(path, info);
	else
		update_pwd_cpy(new_pwd);
	free(new_pwd);
	return (0);
}

static int	handle_chdir_absolute(char *absolute_path)
{
	if (chdir(absolute_path) != 0)
	{
		ft_perror("cd");
		return (1);
	}
	update_pwd_cpy(absolute_path);
	return (0);
}

int	cd_path(char *path, t_tok_info *info)
{
	char		*absolute_path;
	char		*cwd;
	static int	first_call;

	absolute_path = change_to_absolute_path(info, path);
	cwd = getcwd(NULL, 0);
	if (handle_cd_double_dot_error(path, &first_call))
		return (free(cwd), 1);
	if (!cwd && access(".", R_OK | X_OK) == 0)
		return (free(cwd), handle_chdir_current(path, info));
	else
		return (free(cwd), handle_chdir_absolute(absolute_path));
}
