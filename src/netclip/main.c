

/*

  main.c -- main entry point for netclip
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
#include <unistd.h>
#include <getopt.h>
#include "funcs.h"
#include <config.h>

/* Define a few constants */

netclip_sock_t client; // client socket descriptor

// options
static const struct option long_opts[] =
  {
    { "ip",      required_argument, NULL, 'i' },
    { "copy",    required_argument, NULL, 'c' },
    { "file",    required_argument, NULL, 'f' },
    { "paste",   no_argument,       NULL, 'p' },
    { "get",     no_argument,       NULL, 'g' },
    { "help",    no_argument,       NULL, 'h' },
    { "verbose", no_argument,       NULL, 'V' },
    { "version", no_argument,       NULL, 'v' }
  };

static const char *optStr = "i:c:f:pghVv";

static netclip_opts_t options; // program options

/* Static functions */
static int
__get_cmd(netclip_opts_t);

static int
__init_cli(netclip_sock_t, netclip_opts_t);

int main(int argc, char **argv)
{

  int ret;

  /* Get options and place into structure*/
  options = get_options(argc, argv, optStr, long_opts);
  if (options.err)
    {
      fprintf(stderr, "Error parsing options\n");
      return 1;
    }

  /* Initiate connection */
  ret = __init_cli(client, options);
  if (ret < 0)
    {
      fprintf(stderr, "Error connecting to server\n");
      return 1;
    }

  /* Handle command */
  switch(__get_cmd(options))
    {
    case 1:
      /* Copy */
      ret = handle_copy(client, options);
      if (ret < 0)
        return 1;
      break;

    case 2:
      /* Paste */
      ret = handle_paste(client, options);
      if (ret < 0)
        return 1;
      break;

    case 3:
      /* Get */
      ret = handle_get(client, options);
      if (ret < 0)
        return 1;
      break;

    default:
      fprintf(stderr, "Error handling command\n");
      return 1;
      break;
    }

  return 0;
}


static int
__get_cmd(netclip_opts_t opts)
{
  if (opts.copy)
    return 1;
  else if (opts.paste)
    return 2;
  else if (opts.get)
    return 3;
  else
    return -1;
}


static int
__init_cli(netclip_sock_t cli, netclip_opts_t options)
{
  if (options.err) return -1;

  if (!options.host)
    options.host = "127.0.0.1"; // default to local host

  cli = netclip_cli_init(options.host, 8899);
  if (cli < 0)
    return -1;

  return 0;
}
