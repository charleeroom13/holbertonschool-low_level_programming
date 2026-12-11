#include <stdlib.h>
#include <string.h>
#include "session.h"

/**
 * copy_id - makes the session's own copy of an id
 * @id: the caller's string
 *
 * Description: static means only this file can use this helper
 *
 * Return: pointer to the new copy, or NULL on failure
 */
static char *copy_id(const char *id)
{
	char *copy;
	size_t size;

	/* strlen (string length) skips the '\0', so add 1 for it */
	size = strlen(id) + 1;

	/* malloc (memory allocation): get our own box on the heap */
	copy = (char *)malloc(size);
	if (!copy)
		return (NULL);

	/* memcpy (memory copy): fill our box, including the '\0' */
	memcpy(copy, id, size);
	return (copy);
}

/**
 * session_create - builds a session that owns all of its memory
 * @id: session name, copied
 * @uid: user id
 * @data: bytes to store, copied
 * @data_len: number of bytes
 *
 * Return: the new session, or NULL on failure
 */
session_t *session_create(const char *id, unsigned int uid,
		const unsigned char *data, size_t data_len)
{
	session_t *s;

	/* refuse missing input before allocating anything */
	if (!id || (!data && data_len > 0))
		return (NULL);

	s = (session_t *)malloc(sizeof(*s));
	if (!s)
		return (NULL);

	s->uid = uid;

	/* start empty, so no field ever holds a random address */
	s->data = NULL;
	s->data_len = 0;

	/* copy the id: the caller's buffer gets reused later */
	s->id = copy_id(id);

	if (!s->id)
	{
		/* undo step 1, or the struct leaks */
		free(s);
		return (NULL);
	}
	if (data_len > 0)
	{
		s->data = (unsigned char *)malloc(data_len);
		if (!s->data)
		{
			/* undo in reverse: id first, then the struct */
			free(s->id);
			free(s);
			return (NULL);
		}
		memcpy(s->data, data, data_len);
		s->data_len = data_len;
	}
	return (s);
}

/**
 * session_set_data - replaces the data stored in a session
 * @s: session to update
 * @data: new bytes, copied
 * @data_len: number of bytes
 *
 * Return: 1 on success, 0 on failure
 */
int session_set_data(session_t *s, const unsigned char *data, size_t data_len)
{
	unsigned char *tmp;

	/* refuse no session, or a length with no bytes behind it */
	if (!s || (!data && data_len > 0))
		return (0);

	/* clear: free the block, forget its address, zero the length */
	if (data_len == 0)
	{
		free(s->data);
		s->data = NULL;
		s->data_len = 0;
		return (1);
	}
	/* realloc (re-allocation): resize the block, it may move */
	/* tmp (temporary) catches the result, so s->data stays safe */
	tmp = (unsigned char *)realloc(s->data, data_len);

	/* on failure, leave the old block and length untouched */
	if (!tmp)
		return (0);

	/* success: only now replace the pointer */
	s->data = tmp;
	memcpy(s->data, data, data_len);

	/* length goes last, once the new bytes are in */
	s->data_len = data_len;
	return (1);
}

/**
 * session_destroy - frees a session and everything it owns
 * @s: session to free, may be NULL
 */
void session_destroy(session_t *s)
{
	if (!s)
		return;

	/* safe now: id is our own malloc'd copy */
	free(s->id);
	free(s->data);

	/* struct last, since the two lines above read from it */
	free(s);
}
