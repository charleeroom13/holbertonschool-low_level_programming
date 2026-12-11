#include <stdlib.h>
#include <string.h>
#include "store.h"

/**
 * store_init - sets up an empty store
 * @st: store to set up
 */
void store_init(store_t *st)
{
	if (st)
		st->head = NULL;
}

/**
 * store_add - puts a session in the store and takes ownership of it
 * @st: store
 * @s: session, destroyed here if it cannot be stored
 *
 * Return: 1 on success, 0 on failure
 */
int store_add(store_t *st, session_t *s)
{
	node_t *n, *cur;

	/* nothing was handed over, so nothing to free */
	if (!s)
		return (0);
	/* from here, s is ours: store it or destroy it */
	if (!st || !s->id)
	{
		session_destroy(s);
		return (0);
	}
	for (cur = st->head; cur; cur = cur->next)
	{
		/* this exact session is already stored: do not free it */
		if (cur->sess == s)
			return (0);
		/* strcmp (string compare) gives 0 when ids match */
		if (cur->sess && cur->sess->id &&
				strcmp(cur->sess->id, s->id) == 0)
		{
			/* duplicate id: the new one will never be stored */
			session_destroy(s);
			return (0);
		}
	}
	n = (node_t *)malloc(sizeof(*n));
	if (!n)
	{
		/* no node means no way to track s, so destroy it */
		session_destroy(s);
		return (0);
	}
	n->sess = s;
	n->next = st->head;
	st->head = n;
	return (1);
}

/**
 * store_get - finds a session by id
 * @st: store
 * @id: id to look for
 *
 * Return: the session (still owned by the store), or NULL
 */
session_t *store_get(store_t *st, const char *id)
{
	node_t *cur;

	if (!st || !id)
		return (NULL);
	cur = st->head;
	while (cur)
	{
		/* only lends the pointer out: nothing is allocated */
		if (cur->sess && cur->sess->id &&
				strcmp(cur->sess->id, id) == 0)
			return (cur->sess);
		cur = cur->next;
	}
	return (NULL);
}

/**
 * store_delete - removes a session from the store by id
 * @st: store
 * @id: id to delete
 * @out: if not NULL, receives the session and the caller must free it
 *
 * Return: 1 if deleted, 0 if not found
 */
int store_delete(store_t *st, const char *id, session_t **out)
{
	node_t *cur, *prev;

	/* clear out first, so the caller never holds a stale pointer */
	if (out)
		*out = NULL;
	if (!st || !id)
		return (0);
	/* prev (previous) trails one node behind cur (current) */
	prev = NULL;
	cur = st->head;
	while (cur)
	{
		if (cur->sess && cur->sess->id &&
				strcmp(cur->sess->id, id) == 0)
		{
			/* unlink: make the list skip over this node */
			if (prev)
				prev->next = cur->next;
			else
				st->head = cur->next;
			/* out given: hand it over. No out: destroy it */
			if (out)
				*out = cur->sess;
			else
				session_destroy(cur->sess);
			/* the node belongs to the store: always free it */
			free(cur);
			return (1);
		}
		prev = cur;
		cur = cur->next;
	}
	return (0);
}

/**
 * store_destroy - frees every node and session in the store
 * @st: store, left empty and ready to reuse
 */
void store_destroy(store_t *st)
{
	node_t *cur;

	/* no store at all: nothing to do */
	if (!st)
		return;
	/* if already empty, head is NULL and the loop never runs */
	while (st->head)
	{
		/* take the first node */
		cur = st->head;
		/* unhook it first: head never points at freed memory */
		st->head = cur->next;
		/* safe even if sess is NULL (a half-filled node) */
		session_destroy(cur->sess);
		free(cur);
	}
}
