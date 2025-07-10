/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   args_utils.c                                       :+:    :+:            */
/*                                                     +:+                    */
/*   By: rmhazres <rmhazres@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2025/05/16 11:06:31 by rmhazres      #+#    #+#                 */
/*   Updated: 2025/07/10 13:58:12 by jbaetsen      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	count_args(char **args)
{
	int	i;

	i = 0;
	while (args[i])
	{
		i++;
	}
	return (i);
}

int	is_valid_numeric(char *str)
{
	int	i;

	i = 0;
	if (!str || !str[0])
		return (0);
	if (str[i] == '+' || str[i] == '-')
		i++;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

int	convert_digits(char *str, int sign, long long *result)
{
	int			i;
	int			digit;
	long long	res;

	i = 0;
	res = 0;
	while (str[i])
	{
		digit = str[i] - '0';
		if (sign == 1 && res > (LLONG_MAX - digit) / 10)
			return (0);
		if (sign == -1 && res > (LLONG_MIN - digit) / 10)
			return (0);
		res = res * 10 + digit;
		i++;
	}
	*result = res * sign;
	return (1);
}
