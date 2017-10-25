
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

static int
__accept_conn(int server);

static int
__get_cmd(int conn);

static int
__handle_create(int conn, clip_stack_t *stack);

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
      int conn = __accept_conn(server);
      if (conn < 0)
        {
          syslog(NO_ACCEPT);
          stop_daemon(server, stack);
          return 1;
        }

      // interpret what the command is
      char *buffer = malloc (sizeof(NCR_NIL)); // largest command (ironic)
      if (!buffer)
        {
          log_code(MEM_EXHAUST);
          stop_daemon(server, stack);
          return 1
        }

      switch(__get_cmd(conn))
        {
        case 1: /* Create */

          ret = __handle_create(server, stack);
          // TODO: handle ret

          break;

        case 2: /* Read */

          ret = __handle_read(server, stack);

          break;

        case 3: /* get */

          ret = __handle_get(server, stack);

          break;

        case 4: /* Nothing */

          ret = __handle_nothing();

          break;

        default: /* Error */

          return 1;
          break;

        }

      // handle the command accordingly

      // close the connection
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
    host_buf = strdup(addr->sin_addr.s_addr);

  return fd;
}

static int
__get_cmd(int conn)
{
  char *buffer = malloc(sizeof(NCR_NIL));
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

  // command is stored in buffer

  return eval_code(buffer); // evalue what the code is
}


static int
__handle_create(int conn, clip_stack_t *stack, char *host)
{
  // read clipping data

  // store data into node

  // push node to stack

  // done
}

static int
__handle_read(int conn, clip_stack_t *stack)
{
  // get (not pop) top node

  // retrieve data within

  // send data to connection

  // done
}

static int
__handle_get(int conn, clip_stack_t *stack)
{
  // pop top node

  // retrieve data within

  // send data to connection

  // done
}

static int
__handle_nothing(void)
{

}
