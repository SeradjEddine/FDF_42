/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mfekhar <mfekhar@student.42vienna.com      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/26 18:11:16 by mfekhar           #+#    #+#             */
/*   Updated: 2025/06/20 12:19:03 by mfekhar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*fetch_line_from_storage(char **storage_buff)
{
	char	*newline_pos;
	char	*line;
	size_t	len;
	char	*tmp_buff;

	if (!*storage_buff || !**storage_buff)
		return (NULL);
	newline_pos = ft_strchr_gnl(*storage_buff, '\n');
	if (newline_pos == NULL)
		return (NULL);
	len = newline_pos - *storage_buff + 1;
	line = ft_substr_gnl(*storage_buff, 0, len);
	if (!line)
		return (free(*storage_buff), *storage_buff = NULL, NULL);
	tmp_buff = ft_substr_gnl(*storage_buff, len,
			ft_strlen_gnl(*storage_buff + len));
	free(*storage_buff);
	if (!tmp_buff)
	{
		free(line);
		*storage_buff = NULL;
		return (NULL);
	}
	*storage_buff = tmp_buff;
	return (line);
}

static char	*handle_read_ret_val(ssize_t bytes_read,
						char **storage_buff, char *read_buff)
{
	char	*line;
	size_t	len;

	if (bytes_read == 0)
	{
		if (*storage_buff)
		{
			len = ft_strlen_gnl(*storage_buff);
			line = ft_substr_gnl(*storage_buff, 0, len);
			free(*storage_buff);
			*storage_buff = NULL;
		}
		else
			line = NULL;
		free(read_buff);
		return (line);
	}
	else if (bytes_read < 0)
		return (free(read_buff), NULL);
	return (NULL);
}

char	*get_next_line(int fd)
{
	static char	*storage_buff = NULL;
	char		*read_buff;
	char		*tmp_buff;
	char		*line;
	ssize_t		bytes_read;

	read_buff = malloc(BUFFER_SIZE + 1);
	if (!read_buff)
		return (NULL);
	line = fetch_line_from_storage(&storage_buff);
	while (!line)
	{
		bytes_read = read(fd, read_buff, BUFFER_SIZE);
		if (bytes_read <= 0)
			return (handle_read_ret_val(bytes_read, &storage_buff, read_buff));
		tmp_buff = ft_strjoin_gnl(storage_buff, read_buff, bytes_read);
		free(storage_buff);
		if (!tmp_buff)
			return (free(read_buff), storage_buff = NULL, NULL);
		storage_buff = tmp_buff;
		line = fetch_line_from_storage(&storage_buff);
	}
	return (free(read_buff), line);
}
