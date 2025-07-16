/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_list.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmhazres <rmhazres@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 14:20:30 by rmhazres          #+#    #+#             */
/*   Updated: 2025/07/16 11:26:45 by rmhazres         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	count_env(t_env *env)
{
	int	i;

	i = 0;
	while (env)
	{
		i++;
		env = env->next;
	}
	return (i);
}

int	env_add(t_mshell *shell, char *key, char *value)
{
	t_env	*new_node;

	new_node = ft_malloc_s(shell, sizeof(t_env), MEM_LONG);
	if (!new_node)
		return (EXIT_FAILURE);
	new_node->key = key;
	new_node->value = value;
	new_node->next = NULL;
	if (shell->env_list == NULL)
	{
		shell->env_list = new_node;
		return (EXIT_SUCCESS);
	}
	if (get_env(shell->env_list, key))
		set_env(shell, key, value);
	else
		env_add_back(&shell->env_list, new_node);
	return (EXIT_SUCCESS);
}

int	add_env_var(t_mshell *shell, char *env)
int	add_env_var(t_mshell *shell, char *env)
{
	char	*key;
	char	*value;
	char	*equal;

	equal = ft_strchr(env, '=');
	if (equal)
	equal = ft_strchr(env, '=');
	if (equal)
	{
		key = ft_substr_s(shell, env, 0, equal - env);
		key = ft_substr_s(shell, env, 0, equal - env);
		value = ft_strdup_s(shell, equal + 1, MEM_LONG);
		if (!key || !value)
			return (EXIT_FAILURE);
	}
	else
	{
		key = ft_strdup_s(shell, env, MEM_LONG);
		value = NULL;
		if (!key)
			return (EXIT_FAILURE);
	}
	return (env_add(shell, key, value));
}

int	init_env(t_mshell *shell, char **envp)
{
	while (*envp)
	{
		if (add_env_var(shell, *envp) == EXIT_FAILURE)
			return (EXIT_FAILURE);
		envp++;
	}
	return (EXIT_SUCCESS);
	return (EXIT_SUCCESS);
}
