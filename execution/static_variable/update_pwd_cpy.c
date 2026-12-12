/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   update_pwd_cpy.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 23:05:53 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/23 17:05:34 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

char	*get_pwd_cpy_ptr(char *str)
{
	static char	*pwd_cpy = NULL;

	if (!str)
		return (pwd_cpy);
	pwd_cpy = str;
	return (pwd_cpy);
}

char	*get_pwd_cpy_value(void)
{
	char	*pwd_cpy;

	pwd_cpy = get_pwd_cpy_ptr(NULL);
	return (pwd_cpy);
}

void	update_pwd_cpy(char *new_value)
{
	char	*old;

	if (!new_value)
		return ;
	old = get_pwd_cpy_ptr(NULL);
	if (old)
		free(old);
	get_pwd_cpy_ptr(ft_strdup(new_value));
}
