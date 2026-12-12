/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_env.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 10:48:17 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/20 10:48:19 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

t_env	*create_env(char **envp)
{
	t_env	*head;

	if (envp && *envp)
		head = create_normal_enverment(envp);
	else if (envp && !*envp)
		head = create_minimal_enverment();
	else
		head = NULL;
	return (head);
}
