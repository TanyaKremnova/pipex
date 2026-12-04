/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pipex.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tkremnov <tkremnov@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/27 16:39:10 by tkremnov          #+#    #+#             */
/*   Updated: 2025/03/04 13:24:02 by tkremnov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/pipex.h"

static void	close_exit(int pipefd[2])
{
	close(pipefd[0]);
	close(pipefd[1]);
	exit(1);
}

int	ft_pipex(char **argv, char **envp)
{
	int		pipefd[2];
	pid_t	pid1;
	pid_t	pid2;
	int		status;

	if (pipe(pipefd) == -1)
	{
		perror("Error creating pipe");
		exit(1);
	}
	pid1 = child_first(argv, envp, pipefd);
	if (pid1 == -1)
		close_exit(pipefd);
	pid2 = child_second(argv, envp, pipefd);
	if (pid2 == -1)
		close_exit(pipefd);
	close(pipefd[0]);
	close(pipefd[1]);
	waitpid(pid1, NULL, 0);
	waitpid(pid2, &status, 0);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (1);
}
