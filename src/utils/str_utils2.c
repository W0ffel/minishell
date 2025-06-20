/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   str_utils2.c                                       :+:    :+:            */
/*                                                     +:+                    */
/*   By: jbaetsen <jbaetsen@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2025/06/20 12:50:13 by jbaetsen      #+#    #+#                 */
/*   Updated: 2025/06/20 12:50:24 by jbaetsen      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "utils.h"

static unsigned int	ft_numberlength(int num)
{
	unsigned int	len;

	len = 0;
	if (num == 0)
		return (1);
	if (num < 0)
		len += 1;
	while (num != 0)
	{
		num /= 10;
		len++;
	}
	return (len);
}

char	*ft_itoa_s(t_mshell *shell, int n, t_mem_t type)
{
	char			*string;
	unsigned int	num;
	unsigned int	len;

	len = ft_numberlength(n);
	string = (char *)ft_malloc_s(shell, sizeof(char) * (len + 1), type);
	if (string == NULL)
		return (NULL);
	if (n < 0)
	{
		string[0] = '-';
		num = -n;
	}
	else
		num = n;
	if (num == 0)
		string[0] = '0';
	string[len] = '\0';
	while (num != 0)
	{
		string[len - 1] = (num % 10) + '0';
		num = num / 10;
		len--;
	}
	return (string);
}

char	*ft_strjoin_s(char const *s1, char const *s2, t_mshell *sh, t_mem_t t)
{
	int		i;
	int		j;
	char	*str;

	i = 0;
	j = 0;
	if (!s1 || !s2)
		return (NULL);
	str = ft_malloc_s(sh,
			sizeof(char) * (ft_strlen(s1) + ft_strlen(s2) + 1), t);
	if (!str)
		return (NULL);
	while (s1[i] != '\0')
	{
		str[i] = s1[i];
		i++;
	}
	while (s2[j] != '\0')
	{
		str[i + j] = s2[j];
		j++;
	}
	str[i + j] = '\0';
	return (str);
}
