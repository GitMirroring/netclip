
/*

  netclipd_main.c -- main entry point for netclipd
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
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/stat.h>
#include <syslog.h>

// global variables
clip_stack_t *root_stack; // this is the stack for the clippings

/* TODO: add some commandline options */

netclip_sock_t server; // the server socket description

static inline void
__start_log()
{
  openlog("netclipd", LOG_PID | LOG_CONS, LOG_DAEMON);
}

static void
__quit_program()
{
  closelog();
  clip_stack_free(root_stack);
  close(server);
}

/* TODO: make this less catostrophic */

int main(int argc, char **argv)
{

  // Start by forking process
  pid_t pid, sid;

  pid = fork ();
  if (pid < 0)
    exit (EXIT_FAILURE);

  if (pid > 0)
    exit (EXIT_SUCCESS);

  // change file mask
  umask (0);

  // enable logging
  __start_log ();

  // create new session
  sid = setsid ();
  if (sid < 0)
    {
      syslog (LOG_ERR, "Failed to change session ID\n");
      exit (EXIT_FAILURE);
    }

  // change directory
  if ((chdir ("/")) < 0)
    {
      syslog (LOG_ERR, "Failed to change directory\n");
      exit (EXIT_FAILURE);
    }

  // close standard I/O
  close (STDIN_FILENO);
  close (STDOUT_FILENO);
  close (STDERR_FILENO);

  /* First, start the server */
  root_stack = NULL;

  server = netclip_serv_init (8899); // start server on port 8899
  if (server == -1)
    {
      syslog (LOG_ERR, "Failed to init server\n");
      __quit_program();
      exit (EXIT_FAILURE);
    }

  /* Next, accept clients and handle their request */
  int conn;
  struct sockaddr_storage conn_addr;
  socklen_t addr_size = sizeof conn_addr;
  while (conn = accept (server, (struct sockaddr*)&conn_addr, &addr_size))
    {
      int ret; // return value
      char *request = malloc (8);
      ret = netclip_net_recv (conn, request); // read some data

      if (ret < 0)
        {
          syslog (LOG_ERR, "No data was read\n");
          close(conn);
          __quit_program();
          exit (EXIT_FAILURE);
        }

      if (!strcmp(request, NCR_CREAT))
        {
          // handle create
          char *buffer = malloc (512);
          ret = netclip_new_recv (conn, buffer); // read buffer
          if (ret < 0)
            {
              syslog (LOG_ERR, "No clipping read\n");
              close(conn);
              __quit_program();
              exit(EXIT_FAILURE);
            }

          if (!root_stack)
            {
              // set root stack, done
              root_stack = clip_stack_new(buffer);
              syslog(LOG_INFO, "Clip added\n");
            }
          else
            {
              clip_stack_t *new_clip = clip_stack_new(buffer);
              if (!new_clip)
                {
                  syslog(LOG_ERR, "Failed to create new clip\n");
                  close(conn);
                  __quit_program();
                  exit(EXIT_FAILURE);
                }
              clip_stack_push(new_clip, root_stack);
              syslog(LOG_INFO, "Clip added\n");
              close(conn);
            }
        }
      else if (!strcmp(request, NCR_READ))
        {
          // handle read
          clip_stack_t *top = clip_stack_front(root_stack);
          if (!top)
            {
              syslog(LOG_ERR, "Failed to get front clip\n");
              close(conn);
              __quit_program();
              exit(EXIT_FAILURE);
            }

          ret = netclip_net_send(conn, NCR_NIL, top);
          if (ret < 0)
            {
              syslog(LOG_ERR, "Failed to send clip\n");
              close(conn);
              __quit_program();
              exit(EXIT_FAILURE);
            }

          syslog(LOG_INFO, "Clip sent\n");
          close(conn); // done with connection

        }
      else if (!strcmp(request, NCR_GET))
        {
          // handle get
          clip_stack_t *top = clip_stack_pop(root_stack);
          if (!top)
            {
              syslog(LOG_ERR, "Failed to pop top clip\n");
              close(conn);
              __quit_program();
              exit(EXIT_FAILURE);
            }

          ret = netclip_net_send(conn, NCR_NIL, top);
          if (ret < 0)
            {
              syslog(LOG_ERR, "Failed to send clip\n");
              close(conn);
              __quit_program();
              exit(EXIT_FAILURE);
            }

          syslog(LOG_INFO, "Clip sent\n");
          close(conn);

        }
      else if(!strcmp(request, "kill"))
        {
          break; // kill daemon
        }
      else
        {
          syslog(LOG_ERR, "Command not recognized\n");
          close(conn);
        }
    }

  __quit_program();

  return 0;
}
