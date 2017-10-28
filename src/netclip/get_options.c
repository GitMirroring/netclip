
/*

  get_options.c -- function that contains getopt_long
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
#include <getopt.h>
#include "funcs.h"

netclip_opts_t
get_options(int argc, char **argv, const char *optstr, const struct option *opts)
{
  netclip_opts_t options;

  int opt;
  int idx = 0;

  while (1)
    {
      opt = getopt_long(argc, argv, optstr, opts, &idx);

      if (opt == -1)
        break;

      switch(opt)
        {
        case 0:
          if (opts[idx].flag != 0)
            break;

        case 'h':
          options.help = 1;
          break;

        case 'v':
          options.version = 1;
          break;

        case 'V':
          options.verbose = 1;
          break;

        case 'i':
          if (optarg)
            options.host = optarg;
          else
            options.err = 1;

          break;

        case 'c':
          options.copy = optarg;
          break;

        case 'p':
          options.paste = 1;
          break;

        case 'g':
          options.get = 1;
          break;

        case 'f':
          options.outfd = fopen(optarg, "r+"); // read and write file
          if (!options.outfd)
            {
              fprintf(stderr, "Error opening file\n");
              options.err = 1;
              break;
            }

          break;

        case '?':
          options.err = 1;
          break;

        default:
          abort();
        }
    }

  return options;
}
