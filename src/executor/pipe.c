/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmhazres <rmhazres@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 11:21:26 by rmhazres          #+#    #+#             */
/*   Updated: 2025/06/25 11:58:08 by rmhazres         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	wait_for_pid(int amount, int pids[], t_mshell *shell)
{
	int	i;
	int	status;

	i = 0;
	status = -1;
	shell->exit_status = 0;
	while (i < amount)
	{
		waitpid(pids[i], &status, 0);
		if (i == amount -1)
		{
			if (WEXITSTATUS(status))
				shell->exit_status = WEXITSTATUS(status);
			else if (WIFSIGNALED(status))
				shell->exit_status = 128 + WTERMSIG(status);
		}
		i++;
	}
}

static int	prep_pipe(t_command *cmd, int *fds)
{
	if (cmd->next)
	{
		if (pipe(fds) == -1)
			return (ft_printf("error"), -1);
	}
	return (0);
}

static pid_t	run_child(t_command *cmd, t_exec_ctx ctx, t_mshell *shell)
{
	pid_t	pid;

	if (!cmd || !cmd->args || !cmd->args[0])
		return (perror("no args\n"), -1);
	pid = fork();
	if (pid == -1)
		return (perror("Fork"), -1);
	if (pid == 0)
	{
		signal(SIGINT, SIG_DFL);
		signal(SIGQUIT, SIG_DFL);
		if (ctx.prev_fd != -1)
			dup2(ctx.prev_fd, STDIN_FILENO);
		if (cmd->next)
			dup2(ctx.fds[1], STDOUT_FILENO);
		close_fds(ctx.prev_fd, ctx.fds[0], ctx.fds[1]);
		handle_redir(cmd);
		if (is_builtin(cmd))
			exit(run_builtin(cmd, shell));
		else
			check_exec(cmd, shell);
		exit(0);
	}
	return (pid);
}

int	execute_pipeline(t_command *cmd, t_mshell *shell, t_exec_ctx *ctx)
{
	pid_t	pid;

	while (cmd)
	{
		if (prep_pipe(cmd, ctx->fds) < 0)
			return (1);
		pid = run_child(cmd, *ctx, shell);
		if (pid < 0)
			return (1);
		ctx->child_pids[ctx->child_count++] = pid;
		if (cmd->is_heredoc && cmd->heredoc_fd != -1)
		{
			close(cmd->heredoc_fd);
			cmd->heredoc_fd = -1;
		}
		close_parent_fds(cmd, &ctx->prev_fd, ctx->fds);
		cmd = cmd->next;
	}
	wait_for_pid(ctx->child_count, ctx->child_pids, shell);
	return (0);
}
