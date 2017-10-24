
/*

  netclip_main.c -- main entry point for netclip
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


const char *opts_str = "cpgi:";

/* flags and options */

char *host;    // host to connect to
int cmdflag;   // command to execute
char *buffer;  // last argument, stuff to add to

netclip_sock_t sock; // socket

// Handle pushing clip to stack
static int
__handle_copy(int, char *);

// Handle pasting, but leaving
static int
__handle_paste(int, char *);

// Handling pasting and popping
static int
__handle_get(int, char *);

// Handle killing the server
static int
__handle_kill(int, char *);

// Handle printing the help screen
static int
__handle_help();

int main(int argc, char **argv)
{

  // allocate some memory
  buffer = malloc (512);
  host   = malloc (14);

  int c;

  while ((c = getopt(argc, argv, opts_str)) != -1)
    {
      switch (c)
        {
        case 'c':
          cmdflag = 0;
          break;

        case 'p':
          cmdflag = 1;
          break;

        case 'g':
          cmdflag = 2;
          break;

        case 'h':
          cmdflag = 3;
          break;

        case 'k':
          cmdflag = 4;
          break;

        case 'i':
          host = optarg;
          break;

        case '?':
          fprintf(stderr, "Error encountered\n");
          return 1;

        default:
          abort();
        }
    }

  // the last option is the buffer to handle
  buffer = strdup(argv[argc]);

  // initiate the socket
  sock = netclip_cli_init(host, 8899);
  if (sock < 0)
    {
      fprintf(stderr, "Socket could not be created\n");
      return 1;
    }

  int ret;

  // switch command to determine function to use
  switch (cmdflag)
    {
    case 0: /* Copy */

      ret = __handle_copy(sock, buffer);
      if (ret != 0)
        {
          fprintf(stderr, "Handling copy failed\n");
          return 1;
        }

      break;

    case 1: /* Paste */
      char *b = malloc (512);

      ret = __handle_paste(sock, b);
      if (ret != 0)
        {
          fprintf(stderr, "Handling paste failed\n");
          free (b);
          return 1;
        }

      printf("%s\n", b);

      free(b);

      break;

    case 2: /* Get */

      char *b = malloc (512);

      ret = __handle_get(sock, b);
      if (ret != 0)
        {
          fprintf(stderr, "Handling get failed\n");
          free(b);
          return 1;
        }

      printf("%s\n", b);

      free(b);

      break;

    case 3: /* Help */

      __handle_help();

      break;

    case 4: /* KILL */

      __handle_kill(sock);

      break;

    default:
      exit(EXIT_FAILURE);
    }

  return 0;
}

static int
__handle_copy(int fd, char *buf)
{
  // first, send the request

  // then, send the clips
}

static int
__handle_paste(int fd, char *buf)
{

}

static int
__handle_get(int fd, char *buf)
{

}

static int
__handle_help()
{

}

static int
__handle_kill(int fd)
{

}
