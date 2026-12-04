/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tkremnov <tkremnov@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/21 14:01:40 by tkremnov          #+#    #+#             */
/*   Updated: 2025/03/05 10:08:24 by tkremnov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H
# include <fcntl.h> 
# include <sys/wait.h>
# include <sys/types.h>
# include <sys/stat.h> 
# include <errno.h>
# include "libft.h"

# define PATH_MAX 4096

int		ft_pipex(char **argv, char **envp);
pid_t	child_first(char **argv, char **envp, int *pipefd);
pid_t	child_second(char **argv, char **envp, int *pipefd);
void	fork_error(void);
void	file_error(char *abs_path, char **args, int *pipefd, int file);
void	execve_error(char *abs_path, char **args);
void	ft_close(int file_fd, char pipefd);
char	*get_absolute_path(char *cmd, char **envp);
void	exiterr(char **args);
void	free_arr(char *arr[]);

#endif
