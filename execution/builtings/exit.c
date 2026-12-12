/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchafi <bchafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 14:20:54 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/25 11:44:32 by bchafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	is_numeric(char *str)
{
	int				i;
	int				s;
	unsigned long	r;

	1 && (i = 0, s = 1, r = 0);
	while (str[i] == 32 || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '+' || str[i] == '-')
	{
		(str[i] == '-') && (s = -1);
		i++;
	}
	if (!str[i])
		return (0);
	while (ft_isdigit(str[i]))
	{
		r = r * 10 + (str[i] - '0');
		if ((s == 1 && r > LONG_MAX)
			|| (s == -1 && r > (unsigned long)LONG_MAX + 1))
			return (0);
		i++;
	}
	if (str[i] != '\0')
		return (0);
	return (1);
}

int	ft_exit(char **str)
{
	long	ex;

	ex = 0;
	printf("exit\n");
	if (str[1])
	{
		if (!is_numeric(str[1]))
		{
			write(2, "Minishell: exit: ", 18);
			write(2, str[1], ft_strlen(str[1]));
			write(2, ": numeric argument required\n", 29);
			exit(255);
		}
		else if (str[2])
		{
			write(2, "Minishell: exit: too many arguments\n", 36);
			return (1);
		}
		else
			ex = ft_atol(str[1]);
	}
	else
		ex = *get_status_value();
	exit(ex);
	return (0);
}
