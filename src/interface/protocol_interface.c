/*
 * Copyright (C) Ovyl
 */

/**
 * @file protocol_interface.c
 * @author Evan Stoddard
 * @brief
 */

#include "protocol_interface.h"

#include <errno.h>
#include <stdio.h>
#include <unistd.h>

#include <gpio_emul_net/gpio_emul_net_protocol_handler.h>

/*****************************************************************************
 * Definitions
 *****************************************************************************/

/*****************************************************************************
 * Variables
 *****************************************************************************/

static struct {
  unix_server_t *server;
  int client_fd;
} prv_inst = {
    .client_fd = -1,
};

/*****************************************************************************
 * Private Functions
 *****************************************************************************/

/**
 * @brief [TODO:description]
 *
 * @param buf [TODO:parameter]
 * @param size [TODO:parameter]
 * @return [TODO:return]
 */
static int prv_write_function(const void *buf, size_t size) {
  if (prv_inst.client_fd < 0) {
    return -ENOTCONN;
  }

  ssize_t written = write(prv_inst.client_fd, buf, size);

  if (written < 0) {
    return -errno;
  }

  return 0;
}

/**
 * @brief [TODO:description]
 *
 * @param fd [TODO:parameter]
 */
static void prv_on_data_available(int fd) {
  int ret = gpio_emul_net_protocol_data_available(fd);

  if (ret < 0) {
    printf("Failed to process message: %d", ret);
    unix_server_close_client(prv_inst.server, fd);
  }
}

/**
 * @brief [TODO:description]
 *
 * @param fd [TODO:parameter]
 */
static void prv_on_client_connected(int fd) {
  prv_inst.client_fd = fd;

  printf("Client connected!\r\n");
}

/**
 * @brief [TODO:description]
 */
static void prv_on_client_disconnected(void) {
  prv_inst.client_fd = -1;
  printf("Client closed...\r\n");
}

/**
 * @brief [TODO:description]
 *
 * @param payload [TODO:parameter]
 */
static void
prv_handle_on_ident_message(gpio_emul_net_ident_payload_t *payload) {
  printf("Received Ident Payload: %u GPIOs\r\n", payload->num_gpios);
}

/*****************************************************************************
 * Functions
 *****************************************************************************/

void protocol_interface_init(unix_server_t *server) {
  server->callbacks.client_connected = prv_on_client_connected;
  server->callbacks.data_available = prv_on_data_available;
  server->callbacks.client_disconnected = prv_on_client_disconnected;

  gpio_emul_net_set_write_function(prv_write_function);
  gpio_emul_net_callbacks()->on_ident = prv_handle_on_ident_message;
}
