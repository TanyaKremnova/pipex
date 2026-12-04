/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kids_util.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tkremnov <tkremnov@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/28 17:57:50 by tkremnov          #+#    #+#             */
/*   Updated: 2025/03/04 13:02:30 by tkremnov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/pipex.h"

void	fork_error(void)
{
	perror("fork");
	exit(1);
}

void	file_error(char *abs_path, char **args, int *pipefd, int file)
{
	free(abs_path);
	free_arr(args);
	close(pipefd[0]);
	close(pipefd[1]);
	if (file >= 0)
		close(file);
	exit(1);
}

void	execve_error(char *abs_path, char **args)
{
	free(abs_path);
	exiterr(args);
}

void	ft_close(int file_fd, char pipefd)
{
	close(file_fd);
	close(pipefd);
}
