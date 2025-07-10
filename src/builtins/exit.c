/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   exit.c                                             :+:    :+:            */
/*                                                     +:+                    */
/*   By: rmhazres <rmhazres@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2025/05/08 16:38:28 by rmhazres      #+#    #+#                 */
/*   Updated: 2025/07/11 00:06:14 by jbaetsen      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

long long	ft_atoll(char *str, int *valid)
{
	int			i;
	int			sign;
	long long	result;

	i = 0;
	sign = 1;
	result = 0;
	*valid = 0;
	if (!str | !str[0])
		return (0);
	if (!is_valid_numeric(str))
		return (0);
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	if (!convert_digits(str + i, sign, &result))
		return (0);
	*valid = 1;
	return (result * sign);
}

int	is_digits_only(const char *str)
{
	int	i;

	i = 0;
	if (!str || !str[0])
		return (0);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

int	parse_signed_exit_status(t_mshell *shell, char **args)
{
	if (count_args(args) > 2)
	{
		if (ft_strcmp(args[1], "+") == 0 || ft_strcmp(args[1], "-") == 0)
		{
			if (!is_digits_only(args[2]))
			{
				print_err("minishell: ", args[2], "numeric argument required");
				exit_shell(shell, 2, true);
			}
			if (ft_strcmp(args[1], "-") == 0)
				return (-ft_atoi(args[2]));
			else
				return (ft_atoi(args[2]));
		}
	}
	return (0);
}

int	builtin_exit(t_mshell *shell, char **args)
{
	int			valid;
	long long	status;

	if (args[1])
		status = ft_atoll(args[1], &valid);
	if (!valid)
	{
		print_err("minishell: exit", args[1], "numeric argument required");
		status = 2;
		shell->should_exit = true;
		return (status);
	}
	if (count_args(args) > 2
		&& (!is_valid_numeric(args[1]) || is_valid_numeric(args[1])))
	{
		print_err("minishell", args[0], "too many arguments");
		return (EXIT_FAILURE);
	}
	if (args[1])
		status = ft_atoi(args[1]) & 0xFF;
	else
		status = shell->exit_status;
	shell->exit_status = status;
	shell->should_exit = true;
	return (status);
}
