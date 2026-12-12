#include <fcntl.h> /* gives open() and O_* constants */
#include <unistd.h> /* gives write() and close() */
#include "main.h"

/**
 * create_file - creates a file and writes text into it
 * @filename: name of file to create
 * @text_content: NULL terminated string to write
 *
 * Return: 1 on success, -1 on failure
 */
int create_file(const char *filename, char *text_content)
{
	int fd; /* ticket number of open file */

	/* len counts letters, since strlen is not allowed */
	ssize_t len = 0;
	ssize_t sent;

	/* no filename means nothing to create */
	if (filename == NULL)
		return (-1);

	/* O_WRONLY = write only, O_CREAT = create if missing, */
	/* O_TRUNC = empty it if it exists, 0600 = rw------- */
	fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0600);
	if (fd == -1)
		return (-1);

	/* NULL text means keep the empty file and stop here */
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
	/* hand the ticket back */
	close(fd);
	return (1);
}
