#include <fcntl.h> /* gives open() and O_* constants */
#include <stdlib.h> /* gives malloc() and free() */
#include <unistd.h> /* gives read(), write(), and close() */
#include "main.h"

/**
 * read_textfile - reads text file and writes it to standard output
 * @filename: name of file to read
 * @letters: number of letters to read and write
 *
 * Return: number of letters written, or 0 on failure
 */
ssize_t read_textfile(const char *filename, size_t letters)
{
	char *buffer;
	int fd;

	/* start both at -1 (failed) until proven otherwise */
	ssize_t got = -1, sent = -1;

	if (filename == NULL)
		return (0);
	fd = open(filename, O_RDONLY);
	buffer = malloc(letters);

	/* each step only runs if the one before it worked */
	if (fd != -1 && buffer != NULL)
		got = read(fd, buffer, letters);
	if (got != -1)
		sent = write(STDOUT_FILENO, buffer, got);

	/* freeing NULL is safe, so no check is needed */
	free(buffer);
	if (fd != -1)
		close(fd);

	/* condition ? value if yes : value if no */
	return (sent != -1 && sent == got ? sent : 0);
}
