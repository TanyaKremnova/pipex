/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kids.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tkremnov <tkremnov@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/28 17:56:24 by tkremnov          #+#    #+#             */
/*   Updated: 2025/03/04 13:02:45 by tkremnov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/pipex.h"

static void	args_and_path(char *arg, char **envp, char ***args, char **abs_path)
{
	*args = ft_split(arg, ' ');
	if (!*args || (*args)[0] == NULL || (*args)[0][0] == '\0')
		exiterr(*args);
	*abs_path = get_absolute_path((*args)[0], envp);
	if (!*abs_path)
		exiterr(*args);
}

pid_t	child_first(char **argv, char **envp, int *pipefd)
{
	pid_t	pid;
	char	**args;
	char	*abs_path;
	int		infile;

	pid = fork();
	if (pid == -1)
		fork_error();
	if (pid == 0)
	{
		args_and_path(argv[2], envp, &args, &abs_path);
		infile = open(argv[1], O_RDONLY);
		if (infile < 0)
		{
			perror(argv[1]);
			file_error(abs_path, args, pipefd, infile);
		}
		close(pipefd[0]);
		dup2(infile, STDIN_FILENO);
		dup2(pipefd[1], STDOUT_FILENO);
		ft_close(infile, pipefd[1]);
		if (execve(abs_path, args, envp) == -1)
			execve_error(abs_path, args);
	}
	return (pid);
}

pid_t	child_second(char **argv, char **envp, int *pipefd)
{
	pid_t	pid;
	char	**args;
	char	*abs_path;
	int		outfile;

	pid = fork();
	if (pid == -1)
		fork_error();
	if (pid == 0)
	{
		args_and_path(argv[3], envp, &args, &abs_path);
		outfile = open(argv[4], O_WRONLY | O_CREAT | O_TRUNC, 0644);
		if (outfile < 0)
		{
			perror(argv[4]);
			file_error(abs_path, args, pipefd, outfile);
		}
		close(pipefd[1]);
		dup2(pipefd[0], STDIN_FILENO);
		dup2(outfile, STDOUT_FILENO);
		ft_close(outfile, pipefd[0]);
		if (execve(abs_path, args, envp) == -1)
			execve_error(abs_path, args);
	}
	return (pid);
}
