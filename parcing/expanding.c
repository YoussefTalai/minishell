/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expanding.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 10:51:47 by bchafi            #+#    #+#             */
/*   Updated: 2025/07/30 14:23:14 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	**handle_args(char **args, t_tok_info *info, char **str)
{
	char	*new_str;
	char	*r_q_new_str;
	int		i;
	int		count;

	(1) && (new_str = NULL, i = -1, count = 0);
	while (str[++i])
	{
		new_str = expand_str_part(info, str[i]);
		r_q_new_str = remove_qoute(info, new_str);
		if (i == 0 && ft_strcmp(r_q_new_str, "export") == 0)
		{
			if (is_qoute(str[i]))
				info->ex_is_qoute = true;
			args = append_arg(args, count++, r_q_new_str, info->gc);
			args = handle_export_p(info, args, &count, str);
			i = --info->i;
		}
		else
		{
			if (new_str[0] != '\0')
				args = export_normal(info, &count, new_str, args);
		}
	}
	return (args);
}

char	**expanding(t_tok_info *info, char **str)
{
	char	**args;

	args = NULL;
	info->s = 0;
	info->i = 0;
	info->ex_is_qoute = false;
	args = handle_args(args, info, str);
	if (!args)
	{
		args = gc_malloc(sizeof(char *), info->gc);
		if (!args)
			return (NULL);
		args[0] = NULL;
	}
	return (args);
}
