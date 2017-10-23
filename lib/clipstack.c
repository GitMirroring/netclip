

/*

  clip_stack.c -- defininition of clip stack routines
  Copyright (C) 2017  Charlie Sale

  This file is part of netclip

  This program is free software: you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation, either version 3 of the License, or
  (at your option) any later version.

  This program is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with this program.  If not, see <http://www.gnu.org/licenses/>.

*/


#include <netclip.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

clip_stack_t*
clip_stack_new(char *data)
{
  clip_stack_t *tmp;
  tmp->buffer = malloc (sizeof(data)); // allocate buffer to be data's size
  tmp->buffer = strdup (data); // dump string's data into the buffer
  tmp->idx    = -1;
  tmp->left   = NULL;
  //  root->left  = tmp;

  return tmp;
}

void
clip_stack_push(clip_stack_t *child, clip_stack_t *root)
{
  clip_stack_t *tmp = root;
  while (tmp)
    {
      if (tmp->next)
        tmp = tmp->left;
      else
        break;
    }

  tmp->left = child;
  child->idx = tmp->idx++;
}

clip_stack_t*
clip_stack_get_top(clip_stack_t *root)
{
  clip_stack_t *tmp = root;
  while (tmp)
    {
      if (tmp->left)
        tmp = tmp->left;
      else
        break;
    }

  return tmp;
}

clip_stack_t*
clip_stack_pop(clip_stack_t *root)
{
  clip_stack_t *tmp = root;
  while (tmp)
    {
      if (tmp->left->left)
        tmp = tmp->left;
      else
        break;
    }

  clip_stack_t *ret = tmp->left;

  tmp->left = NULL;

  return ret;
}

void
clip_stack_free(clip_stack_t *root)
{
  clip_stack_t *tmp = root;
  while (tmp)
    {
      // try to isolate the left
      // most likely will not work
      clip_stack_t *t = tmp->left;
      clip_stack_t *_t = tmp;
      tmp = NULL;

      free(_t);

      tmp = t;
    }
}
