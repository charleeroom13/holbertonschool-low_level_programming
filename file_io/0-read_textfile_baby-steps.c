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
	/* buffer: a tray to carry text from file to screen */
	char *buffer;

	/* fd = File Descriptor: ticket number of open file */
	int fd;

	/* ssize_t = Signed SIZE Type: a count that can also be -1 */
	ssize_t got;
	ssize_t sent;

	/* NULL means no filename, so there is nothing to open */
	if (filename == NULL)
		return (0);

	/* open to read only, because we never change the file */
	fd = open(filename, O_RDONLY);
	if (fd == -1)
		return (0);

	/* malloc = Memory Allocation: borrow space for the text */
	buffer = malloc(sizeof(char) * letters);
	if (buffer == NULL)
	{
		close(fd);
		return (0);
	}

	/* copy up to "letters" bytes from file into tray */
	got = read(fd, buffer, letters);

	/* reading is done, so hand ticket back */
	close(fd);
	if (got == -1)
	{
		free(buffer);
		return (0);
	}

	/* send only what was read, which may be less than asked */
	sent = write(STDOUT_FILENO, buffer, got);

	/* give borrowed memory back to avoid a leak */
	free(buffer);

	/* a failed (-1) or short write counts as failure */
	if (sent != got)
		return (0);

	return (sent);
}
