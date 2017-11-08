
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
#include <ifaddrs.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <linux/if_link.h>

static char*
__get_localhost(void);

int
nc_init(nc_session_t *session, char *host, int port)
{
  int ret;

  /* Connect to server */
  session->conn = netclip_cli_init(host, port);
  if (session->conn < 0)
    return -1;

  /* Get local data */
  session->local_host = __get_localhost();
  if (!session->local_host)
    return -1;

  /* stat stack */
  // TODO: Need to write server side for this function

  return 0;
}

int
nc_close(nc_session_t *session)
{
  netclip_net_close(session->conn);

  // these may be stack allocated, so they might need to get changed
  free(session->clip);
  free(session->local_host);

  // this should be heap allocated
  free(session);

  return 0;
}

static char*
__get_localhost(void)
{
  struct ifaddrs *ifaddrs, *ifa;
  int fam, s, n;
  char *host = malloc(NI_MAXHOST);
  if (!host)
    return NULL;

  if (getifaddrs(&ifaddrs) < 0)
    return NULL;

  for (ifa = ifaddrs, n = 0; ifa != NULL; ifa = ifa->ifa_next, n++)
    {
      if (ifa->ifa_addr == NULL)
        continue;

      fam = ifa->ifa_addr->sa_family;
      if (fam == AF_INET || fam == AF_INET6)
        {
          s = getnameinfo(ifa->ifa_addr, (fam == AF_INET) ? sizeof(struct sockaddr_in) :
                          sizeof(struct sockaddr_in6),
                          host, NI_MAXHOST, NULL, 0, NI_NUMERICHOST);
          if (s != 0) return NULL;
        }
    }

  freeifaddrs(ifaddrs);

  return host;
}
