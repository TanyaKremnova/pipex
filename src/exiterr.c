/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exiterr.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tkremnov <tkremnov@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/27 16:41:47 by tkremnov          #+#    #+#             */
/*   Updated: 2025/03/03 13:39:04 by tkremnov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/pipex.h"

static void	err_enoent(char **args)
{
	ft_putstr_fd("command not found: ", 2);
	ft_putendl_fd(args[0], 2);
	free_arr(args);
	exit(127);
}

static void	err_eacces(char **args)
{
	ft_putstr_fd("permission denied: ", 2);
	ft_putendl_fd(args[0], 2);
	free_arr(args);
	exit(126);
}

static void	err_enoexec(char **args)
{
	ft_putstr_fd("exec format error: ", 2);
	ft_putendl_fd(args[0], 2);
	free_arr(args);
	exit(126);
}

void	exiterr(char **args)
{
	if (!args || !args[0] || args[0][0] == '\0')
	{
		ft_putstr_fd("command not found: ", 2);
		if (args && args[0])
			ft_putendl_fd(args[0], 2);
		else
			ft_putendl_fd("(null)", 2);
		free_arr(args);
		exit(127);
	}
	if (errno == ENOENT)
		err_enoent(args);
	else if (errno == EACCES)
		err_eacces(args);
	else if (errno == ENOEXEC)
		err_enoexec(args);
	else
	{
		perror(args[0]);
		free_arr(args);
		exit(127);
	}
}
