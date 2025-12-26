/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yhaouas <yhaouas@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/25 18:24:18 by yhaouas           #+#    #+#             */
/*   Updated: 2025/12/26 18:00:56 by yhaouas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	ft_check(char *Buffer, char **Storage)
{
	char	*new_storage;

	new_storage = ft_strjoin(*Storage, Buffer);
	free(*Storage);
	if (!new_storage)
		return (1);
	*Storage = new_storage;
	if (ft_strchr(*Storage, '\n'))
		return (0);
	return (2);
}

static char	*get_from_file(int fd, char *Storage)
{
	int		read_part;
	char	*buffer;
	int		check;

	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (free(Storage), NULL);
	while (1)
	{
		read_part = read(fd, buffer, BUFFER_SIZE);
		if (read_part == 0)
			return (free(buffer), Storage);
		if (read_part < 0)
		{
			free(Storage);
			return (NULL);
		}
		buffer[read_part] = '\0';
		check = ft_check(buffer, &Storage);
		if (check == 1)
			return (NULL);
		if (check == 0)
			break ;
	}
	return (free(buffer), Storage);
}

static char	*get_line(char *Storage)
{
	int		length;

	length = 0;
	while (Storage[length] != '\n' && Storage[length])
		length++;
	return (ft_substr(Storage, 0, ++length));
}

static char	*update_storage(char *storage)
{
	int		length;
	char	*new_storage;

	length = 0;
	while (storage[length] != '\n' && storage[length])
		length++;
	if (storage[length] == '\n')
		length++;
	new_storage = ft_strdup(&storage[length]);
	free(storage);
	if (new_storage[0] == '\0' && new_storage)
	{
		free(new_storage);
		return (NULL);
	}
	return (new_storage);
}

char	*get_next_line(int fd)
{
	static char	*storage;
	char		*next_line;

	if (fd > OPEN_MAX || BUFFER_SIZE <= 0 || fd < 0)
		return (NULL);
	storage = get_from_file(fd, storage);
	if (!storage)
		return (NULL);
	next_line = get_line(storage);
	storage = update_storage(storage);
	return (next_line);
}
