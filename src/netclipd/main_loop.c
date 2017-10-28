
/*

  main_loop.c -- the actual main loop of the daemon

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

#include "funcs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netclip.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <memory.h>
#include <config.h>

static int
__accept_conn(int server, char *host_buf);

static int
__get_cmd(int conn);

static int
__handle_create(int conn, clip_stack_t *stack, char *host);

static int
__handle_read(int conn, clip_stack_t *stack);

static int
__handle_get(int conn, clip_stack_t *stack);

static int
__handle_nothing(void);

int
main_loop(int server, clip_stack_t *stack)
{
  int ret; // gen purpose return value

  while (1)
    {
      // read a connection

      int conn = __accept_conn(server, NULL);
      if (conn < 0)
        {
          log_code(NO_ACCEPT);
          //          stop_daemon(server, stack);
          return 1;
        }

      // if daemon should be killed
      int kill = 0;

      switch(__get_cmd(conn))
        {
          /* TODO: Change the numbers to macros */

        case 1: /* Create */

          ret = __handle_create(server, stack, NULL);
          if (ret) return 1;

          break;

        case 2: /* Read */
          ret = __handle_read(server, stack);
          if (ret < 0) return 1;

          break;

        case 3: /* get */

          ret = __handle_get(server, stack);
          if (ret < 0) return 1;

          break;

        case 4: /* Nothing */

          ret = __handle_nothing();
          if (ret < 0) return 1;

          kill = 1; // let nothing kill the daemon

          break;

        default: /* Error */
          log_code(NO_CMD);
          return 1;
          break;

        }
      // close the connection
      close (conn);

      if (kill) break; // break while loop, thus returning
    }

  return 0; // if loop is broken and not returned, it is successful
}


static int
__accept_conn(int server, char* host_buf)
{
  int fd;

  struct sockaddr_storage conn_addr;
  socklen_t addrsize = sizeof(conn_addr);

  // accept conn
  fd = accept(server, (struct sockaddr *) &conn_addr, &addrsize);
  if (fd < 0)
    return -1;

  struct sockaddr_in * addr = (struct sockaddr_in *) &conn_addr;

  // this may throw an error
  if (host_buf)
    {
      #warning Host_buffer will still be set to NULL
      host_buf = NULL;
    }

  return fd;
}

static int
__get_cmd(int conn)
{
  int ret;

  char *buffer = malloc(sizeof(NCR_NIL));
  if (!buffer)
    {
      log_code(MEM_EXHAUST);
      return -1;
    }

  ret = netclip_net_recv(conn, buffer);
  if (ret < 0)
    {
      log_code(READ_ERR);
      return -1;
    }

  // command is stored in buffer

  ret = eval_code(buffer); // evalue what the code is
  free(buffer);

  return ret;
}


static int
__handle_create(int conn, clip_stack_t *stack, char *host)
{
  // read clipping data
  char *buffer = malloc (512); // good size for clip
  if (!buffer)
    {
      log_code(MEM_EXHAUST);
      return -1;
    }

  int ret = netclip_net_recv(conn, buffer);
  if (ret < 0)
    {
      log_code(READ_ERR);
      return -1;
    }

  // store data into node
  clip_t *clip = clip_new(buffer, host);
  if (!clip)
    {
      log_code(MEM_EXHAUST);
      return -1;
    }

  // push node to stack
  ret = clip_stack_push(stack, clip);
  if (ret < 0)
    {
      log_code(PUSH_ERR);
      return -1;
    }

  // done

  free(buffer);
  free(clip);

  return 0; // success
}

static int
__handle_read(int conn, clip_stack_t *stack)
{
  // get (not pop) top node
  clip_t *clip = clip_stack_get_top(stack);
  if (!clip)
    {
      log_code(GET_ERR);
      return -1;
    }

  // send data to connection
  int ret = netclip_net_send(conn, NCR_NIL, clip);
  if (ret < 0)
    {
      log_code(WRITE_ERR);
      return -1;
    }

  free(clip);

  return 0;
}

static int
__handle_get(int conn, clip_stack_t *stack)
{
  // pop top node
  clip_t *clip = clip_stack_pop(stack);
  if (!clip)
    {
      log_code(POP_ERR);
      return -1;
    }

  // send data to connection
  int ret = netclip_net_send(conn, NCR_NIL, clip);
  if (ret < 0)
    {
      log_code(WRITE_ERR);
      return -1;
    }

  free(clip);

  // done
}

static int
__handle_nothing(void)
{
  return 0; // There is nothing to really do for this for now...
}
