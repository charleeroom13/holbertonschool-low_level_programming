#include <fcntl.h> /* gives open() and O_* constants */
#include <unistd.h> /* gives write() and close() */
#include "main.h"

/**
 * append_text_to_file - appends text at the end of a file
 * @filename: name of file to append to
 * @text_content: NULL terminated string to add
 *
 * Return: 1 on success, -1 on failure
 */
int append_text_to_file(const char *filename, char *text_content)
{
	int fd; /* ticket number of open file */

	ssize_t len = 0;
	ssize_t sent;

	if (filename == NULL)
		return (-1);

	/* O_WRONLY = write only, O_APPEND = add to the end */
	/* No O_CREAT, so a missing file makes open fail */
	fd = open(filename, O_WRONLY | O_APPEND);
	if (fd == -1)
		return (-1);

	/* NULL text: file opened, so it exists and is writable */
	if (text_content != NULL)
	{
		/* walk along string until the end marker */
		while (text_content[len] != '\0')
			len++;

		sent = write(fd, text_content, len);

		/* -1 or a short write means failure */
		if (sent != len)
		{
			close(fd);
			return (-1);
		}
	}

	close(fd);
	return (1);
}
