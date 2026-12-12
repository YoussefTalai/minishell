/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 12:53:50 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/19 13:53:35 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	echo(char **str, t_tok_info *info)
{
	int	flag;
	int	j;

	flag = 1;
	j = 1;
	while (str[j] && ft_strncmp(str[j], "-n", 2) == 0)
	{
		info->i = 2;
		while (str[j][info->i] == 'n')
			info->i++;
		if (str[j][info->i] != '\0')
			break ;
		flag = 0;
		j++;
	}
	while (str[j])
	{
		ft_putstr_fd(str[j], 1);
		if (str[j + 1])
			ft_putstr_fd(" ", 1);
		j++;
	}
	if (flag)
		ft_putstr_fd("\n", 1);
	return (0);
}
