/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmhazres <rmhazres@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 19:08:53 by jbaetsen          #+#    #+#             */
/*   Updated: 2025/07/13 16:20:06 by rmhazres         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"

t_lexstate	handle_char(t_mshell *shell, t_lexer *l, char c)
{
	printf("innn handle char ??? the state is %u and the char is %c \n", l->state, c);
	if (l->state == LEXER_DEFAULT)
		return (default_state(shell, l, c));
	else if (l->state == LEXER_ASSIGN)
		return (assign_state(shell, l, c));
	else if (l->state == LEXER_SQUOTE)
		return (s_quote_state(shell, l, c));
	else if (l->state == LEXER_DQUOTE)
		return (d_quote_state(shell, l, c));
	else if (l->state == LEXER_ENV || l->state == LEXER_QUOTED_ENV)
		return (env_state(shell, l, c));
	else if (l->state == LEXER_REDIR_IN || l->state == LEXER_REDIR_OUT)
		return (redir_state(shell, l, c));
	return (LEXER_ERROR);
}

void	init_lexer(t_mshell *shell, t_lexer *l)
{
	ft_bzero(l, sizeof(t_lexer));
	l->input = shell->line;
	l->index = 0;
	l->state = LEXER_DEFAULT;
	l->buffer = NULL;
	l->tokens = NULL;
	l->current_quote_id = 0;
	l->in_dquote = false;
	l->space = false;
}

int process_line_loop(t_mshell *shell, t_lexer *l)
{
    char c;
    size_t len = ft_strlen(l->input); // Add this

    while (l->index <= len) // Change condition to process until end
    {
        c = l->input[l->index];
        // ... existing space/tab handling ...

        printf("*****just before handle char  %u and the char is %c \n", l->state, c);
        if (c) // Only process non-null characters normally
        {
            l->state = handle_char(shell, l, c);
            if (l->state == LEXER_ERROR)
                return (0);
        }
        else // Handle \0 by forcing token finalization
        {
            if (l->buffer && *l->buffer)
                add_token(shell, l, find_token_type(l->buffer, l->state));
            break;
        }
        l->index++;
    }
    return (1);
}

t_token	*lexer(t_mshell *shell)
{
	t_lexer	*l;

	if (!shell->line || *(shell->line) == '\0')
		return (NULL);
	l = ft_malloc_s(shell, sizeof(t_lexer), MEM_TEMP);
	if (!l)
		return (NULL);
	init_lexer(shell, l);
	if (!process_line_loop(shell, l))
		return (NULL);
	// printf("lexer %u\n",l->state);
	//  printf("lexer inside  %s\n",l->buffer);
	if (!finalize_tokens(shell, l))
		return (NULL);
	if (!validate_tokens(l))
	{
		print_err("minishell", "syntax error: unexpected end after", "'|'");
		return (NULL);
	}
	return (l->tokens);
}
