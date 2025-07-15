/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   exit.c                                             :+:    :+:            */
/*                                                     +:+                    */
/*   By: rmhazres <rmhazres@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2025/05/08 16:38:28 by rmhazres      #+#    #+#                 */
/*   Updated: 2025/07/14 17:01:18 by jbaetsen      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	parse_sign(const char *str, int *sign)
{
	if (str[0] == '-' || str[0] == '+')
	{
		if (str[0] == '-')
			*sign = -1;
		else
			*sign = 1;
		return (1);
	}
	*sign = 1;
	return (0);
}

int	convert_ll(const char *str, int sign, long long *res)
{
	int			i;
	long long	tmp;
	int			digit;

	i = 0;
	tmp = 0;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		digit = str[i] - '0';
		if (sign == 1 && tmp > (LLONG_MAX - digit) / 10)
			return (0);
		if (sign == -1 && (tmp * -1) < (LLONG_MIN + digit) / 10)
			return (0);
		tmp = tmp * 10 + digit;
		i++;
	}
	*res = tmp * sign;
	return (1);
}

int	is_valid_ll(const char *str, long long *out)
{
	int		sign;
	int		start;

	if (!str || !str[0])
		return (0);
	start = parse_sign(str, &sign);
	if (!str[start])
		return (0);
	return (convert_ll(str + start, sign, out));
}

int	builtin_exit(t_mshell *shell, char **args)
{
	long long	val;
	int			status;

	if (count_args(args) >= 2)
	{
		if (!is_valid_ll(args[1], &val))
		{
			print_err("mini: exit: ", args[1], ": numeric argument required");
			shell->should_exit = true;
			return (2);
		}
		if (count_args(args) > 2)
		{
			print_err("exit\nminishell: ", args[0], ": too many arguments");
			return (EXIT_FAILURE);
		}
		status = (int)(val & 0xFF);
	}
	else
		status = shell->exit_status;
	shell->exit_status = status;
	shell->should_exit = true;
	return (status);
}
