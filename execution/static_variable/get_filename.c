/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_filename.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 23:05:59 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/20 23:06:01 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

char	**get_filename_ptr(void)
{
	static char	*pwd_cpy;

	return (&pwd_cpy);
}

char	*get_filename_value(void)
{
	char	**pwd_cpy;

	pwd_cpy = get_filename_ptr();
	return (*pwd_cpy);
}

void	update_filename(char *new_value)
{
	char	**new_file_name;

	new_file_name = get_filename_ptr();
	*new_file_name = new_value;
}
