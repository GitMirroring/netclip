/*

  command_handlers.c -- Handlers for each command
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
#include "funcs.h"
#include <config.h>

static int
__get_fsize(FILE*);

static int
__set_copy(netclip_opts_t);

int
handle_copy(int conn, netclip_opts_t options)
{
  int ret; // general purpose return value

  // make a clip
  if (options.outfd)
    {
      ret = __set_copy(options);
      if (ret < 0)
        {
          fprintf(stderr, "Error reading file\n");
          return -1;
        }
    }

  clip_t *tmp = clip_new(options.copy, NULL); // TODO: paste in local id
  if (!tmp)
    {
      fprintf(stderr, "Error creating clipping\n");
      return -1;
    }

  // send data to host with command
  ret = netclip_net_send(conn, NCR_CREAT, tmp);
  if (ret < 0)
    {
      fprintf(stderr, "Error sending clipping\n");
      return -1;
    }

  // done
  free(tmp);

  return 0;
}

int
handle_paste(int conn, netclip_opts_t options)
{
  int ret;

  if (options.err)
    {
      fprintf(stderr, "Error in options is set\n");
      return -1; // option error is set...
    }

  // send command
  ret = netclip_net_send(conn, NCR_READ, NULL);
  if (ret < 0)
    {
      fprintf(stderr, "Error sending command\n");
      return -1;
    }

  // read clipping
  char *buf = malloc(512);
  if (!buf)
    {
      fprintf(stderr, "Could not allocate buffer\n");
      return -1;
    }

  ret = netclip_net_recv(conn, buf);
  if (ret < 0)
    {
      fprintf(stderr, "Could not read data\n");
      return -1;
    }

  // For now, output to given stream
  if (!options.outfd)
      options.outfd = stdout; // this may not work...

  fprintf(options.outfd, "%s\n", buf);

  free(buf);

  // done

  return 0;
}

int
handle_get(int conn, netclip_opts_t options)
{
  int ret;

  // send command
  ret = netclip_net_send(conn, NCR_GET, NULL);
  if (ret < 0)
    {
      fprintf(stderr, "Could not send command\n");
      return -1;
    }

  char *buf = malloc(512);
  if (!buf)
    {
      fprintf(stderr, "Error allocating buffer\n");
      return -1;
    }

  // read data
  ret = netclip_net_recv(conn, buf);
  if (ret < 0)
    {
      fprintf(stderr, "Error recieving data\n");
    }

  if (!options.outfd)
    options.outfd = stdout;

  fprintf(options.outfd, "%s\n", buf);

  free(buf);

  return 0;
}


static int
__get_fsize(FILE *f)
{
  fseek(f, 0L, SEEK_END);
  int s = ftell(f);
  rewind(f);

  return s;
}

static int
__set_copy(netclip_opts_t options)
{
  options.copy = NULL; // clear the pointer

  options.copy = malloc(__get_fsize(options.outfd));
  if (!options.copy)
    {
      fprintf(stderr, "Error allocating copy buffer\n");
      return -1;
    }

  int ret = fread(options.copy, 1, __get_fsize(options.outfd), options.outfd);
  if (ret < 0)
    {
      fprintf(stderr, "Error encountered in reading file\n");
      return -1;
    }

  return 0;
}
