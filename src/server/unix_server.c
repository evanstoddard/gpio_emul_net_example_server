/*
 * Copyright (C) Ovyl
 */

/**
 * @file unix_server.c
 * @author Evan Stoddard
 * @brief
 */

#include "unix_server.h"

#include <errno.h>

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include <netinet/in.h>
#include <sys/socket.h>

#include <unistd.h>

/*****************************************************************************
 * Definitions
 *****************************************************************************/

/*****************************************************************************
 * Variables
 *****************************************************************************/

/*****************************************************************************
 * Private Functions
 *****************************************************************************/

/**
 * @brief [TODO:description]
 *
 * @param instance [TODO:parameter]
 * @return [TODO:return]
 */
static int prv_poll_loop(unix_server_t *instance) {
  while (true) {
    int ret = poll(&instance->client_poll_fd, 1, -1);

    if (ret < 0) {
      return -errno;
    }

    struct pollfd *poll_fd = &instance->client_poll_fd;

    if (poll_fd->revents & POLLPRI || poll_fd->revents & POLLHUP) {
      return -ECONNABORTED;
    }

    if (poll_fd->revents & POLLIN) {
      if (instance->callbacks.data_available == NULL) {
        continue;
      }

      instance->callbacks.data_available(instance->client_poll_fd.fd);
    }
  }
}

/**
 * @brief [TODO:description]
 *
 * @param instance [TODO:parameter]
 * @return [TODO:return]
 */
static int prv_server_loop(unix_server_t *instance) {
  if (bind(instance->server_fd, (struct sockaddr *)&instance->in_addr,
           sizeof(instance->in_addr)) < 0) {
    return -errno;
  }

  if (listen(instance->server_fd, 1) < 0) {
    return -errno;
  }

  while (true) {

    struct sockaddr_in client_addr;
    socklen_t addr_len = sizeof(client_addr);

    int client_fd =
        accept(instance->server_fd, (struct sockaddr *)&client_addr, &addr_len);

    if (client_fd < 0) {
      return -errno;
    }

    if (instance->callbacks.client_connected != NULL) {
      instance->callbacks.client_connected(client_fd);
    }

    memset(&instance->client_poll_fd, 0, sizeof(struct pollfd));
    instance->client_poll_fd.fd = client_fd;
    instance->client_poll_fd.events = POLLIN | POLLPRI | POLLHUP;

    (void)prv_poll_loop(instance);

    close(client_fd);

    if (instance->callbacks.client_disconnected != NULL) {
      instance->callbacks.client_disconnected();
    }
  }

  return 0;
}

/*****************************************************************************
 * Functions
 *****************************************************************************/

/**
 * @brief [TODO:description]
 *
 * @param instance [TODO:parameter]
 * @return [TODO:return]
 */
int unix_server_init(unix_server_t *instance, const char *server_path) {
  if (instance == NULL || server_path == NULL) {
    return -EINVAL;
  }

  memset(instance, 0, sizeof(unix_server_t));

  instance->server_fd = socket(AF_UNIX, SOCK_STREAM, 0);

  if (instance->server_fd < 0) {
    int err = errno;
    return -err;
  }

  if (remove(server_path) == -1 && errno != ENOENT) {
    return -errno;
  }

  memset(&instance->in_addr, 0, sizeof(struct sockaddr_un));
  instance->in_addr.sun_family = AF_UNIX;
  strncpy(instance->in_addr.sun_path, server_path,
          sizeof(instance->in_addr.sun_path) - 1);

  return 0;
}

/**
 * @brief [TODO:description]
 *
 * @param instance [TODO:parameter]
 * @return [TODO:return]
 */
int unix_server_start(unix_server_t *instance) {
  if (instance == NULL) {
    return -EINVAL;
  }

  return prv_server_loop(instance);
}

void unix_server_close_client(unix_server_t *instance, int fd) {
  if (instance == NULL) {
    return;
  }

  if (fd < 0) {
    return;
  }

  close(fd);
}
