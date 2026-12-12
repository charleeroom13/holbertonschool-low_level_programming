#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/**
 * close_fd - closes a file descriptor, exits with 100 if it fails
 * @fd: file descriptor to close
 */
static void close_fd(int fd)
{
	if (close(fd) == -1) /* close gives back -1 when it fails */
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd);
		exit(100);
	}
}

/**
 * error_exit - prints a read or write error and exits
 * @code: exit code, 98 for a read error, 99 for a write error
 * @name: name of the file that failed
 */
static void error_exit(int code, char *name)
{
	/* dprintf = Descriptor PRINT Formatted: printf for any fd */
	if (code == 98)
		dprintf(STDERR_FILENO,
			"Error: Can't read from file %s\n", name);
	else
		dprintf(STDERR_FILENO, "Error: Can't write to %s\n", name);
	exit(code);
}

/**
 * copy_data - copies everything from one open file to another
 * @fd_from: descriptor to read from
 * @fd_to: descriptor to write to
 * @from: name of the source file, for error messages
 * @to: name of the destination file, for error messages
 */
static void copy_data(int fd_from, int fd_to, char *from, char *to)
{
	ssize_t got, sent;

	/* buffer: a 1,024 byte tray carried from one file to other */
	char buffer[1024];

	/* read up to 1024 bytes at a time to save system calls */
	got = read(fd_from, buffer, 1024);
	while (got > 0)
	{
		/* write exactly the bytes we just read, no more */
		sent = write(fd_to, buffer, got);
		if (sent != got)
			error_exit(99, to);
		got = read(fd_from, buffer, 1024);
	}
	/* read gives 0 at the end of file, and -1 on a real error */
	if (got == -1)
		error_exit(98, from);
}

/**
 * main - copies the content of a file to another file
 * @argc: number of arguments
 * @argv: array of arguments
 *
 * Return: 0 on success, or exits with 97, 98, 99 or 100
 */
int main(int argc, char *argv[])
{
	int fd_from, fd_to;

	/* need exactly: program name, file_from, file_to */
	if (argc != 3)
	{
		dprintf(STDERR_FILENO, "Usage: cp file_from file_to\n");
		exit(97);
	}

	fd_from = open(argv[1], O_RDONLY);
	if (fd_from == -1)
		error_exit(98, argv[1]);

	/* 0664 = rw-rw-r-- when created, O_TRUNC empties an old file */
	fd_to = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0664);
	if (fd_to == -1)
		error_exit(99, argv[2]);

	copy_data(fd_from, fd_to, argv[1], argv[2]);

	close_fd(fd_from);
	close_fd(fd_to);
	return (0);
}
