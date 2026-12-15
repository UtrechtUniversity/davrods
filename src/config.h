/**
 * \file
 * \brief     Davrods configuration.
 * \author    Chris Smeele
 * \copyright Copyright (c) 2016-2020, Utrecht University
 *
 * This file is part of Davrods.
 *
 * Davrods is free software: you can redistribute it and/or modify it under the
 * terms of the GNU Lesser General Public License as published by the Free
 * Software Foundation, either version 3 of the License, or (at your option)
 * any later version.
 *
 * Davrods is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Lesser General Public License
 * for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with Davrods.  If not, see <http://www.gnu.org/licenses/>.
 */
#ifndef _DAVRODS_CONFIG_H_
#define _DAVRODS_CONFIG_H_

#include "mod_davrods.h"

// Configuration enums used in the Davrods config struct and elsewhere. {{{

typedef enum davrods_auth_scheme_t {
  DAVRODS_AUTH_NATIVE = 1,
  DAVRODS_AUTH_PAM,
} davrods_auth_scheme_t;

typedef enum davrods_anon_mode_t {
  DAVRODS_ANONYMOUS_MODE_OFF = 1,
  DAVRODS_ANONYMOUS_MODE_ON,
} davrods_anon_mode_t;

typedef struct davrods_session_parameters_t {
  davrods_auth_scheme_t auth_scheme;
  davrods_anon_mode_t anon_mode;
} davrods_session_parameters_t;

// }}}

/**
 * \brief Davrods per-directory config structure.
 */
typedef struct {
  // A zero / NULL value indicates an unset option.
  const char *rods_host;
  uint16_t rods_port;
  const char *rods_zone;
  const char *rods_default_resource;
  const char *rods_env_file;
  const char
      *rods_exposed_root; // Note: This is not necessarily a path, see below.
  size_t rods_tx_buffer_size;
  size_t rods_rx_buffer_size;

  enum {
    // Need to have something other than a bool to recognize the 'unset' state.
    DAVRODS_TMPFILE_ROLLBACK_OFF = 1,
    DAVRODS_TMPFILE_ROLLBACK_ON,
  } tmpfile_rollback;

  enum {
    DAVRODS_CHECKSUM_ON_WRITE_OFF = 1,
    DAVRODS_CHECKSUM_ON_WRITE_ON,
  } checksum_on_write;

  // Only register checksums on write for objects up to this size in bytes.
  // 0 = unset (no limit), -1 = explicitly no limit.
  apr_off_t checksum_on_write_max_size;

  const char *locallock_lockdb_path;

  davrods_auth_scheme_t rods_auth_scheme;

  davrods_anon_mode_t anonymous_mode;

  const char *anonymous_auth_username;
  const char *anonymous_auth_password;

  int rods_auth_ttl; // In hours.

  enum {
    //                               rods_exposed_root conf value => actual path
    //                               used
    //                               ------------------------------------------------------------------------------
    DAVRODS_ROOT_CUSTOM_DIR = 1, //             <path>           => <path>
    DAVRODS_ROOT_ZONE_DIR,       //             Zone             => /<zone>
    DAVRODS_ROOT_HOME_DIR, //             Home             => /<zone>/home (not
                           //             the user's home collection!)
    DAVRODS_ROOT_USER_DIR, //             User             =>
                           //             /<zone>/home/<username>
  } rods_exposed_root_type;

  enum {
    DAVRODS_TICKET_MODE_OFF = 1,
    DAVRODS_TICKET_MODE_READ_ONLY,
    DAVRODS_TICKET_MODE_READ_WRITE,
  } ticket_mode;

  enum {
    DAVRODS_HTML_EMIT_TICKETS_OFF = 1,
    DAVRODS_HTML_EMIT_TICKETS_ON,
  } html_emit_tickets;

  const char *html_head;
  const char *html_header;
  const char *html_footer;

  enum {
    // Relevant only for webbrowser-style clients.
    // Prevents inline display of data objects.
    DAVRODS_FORCE_DOWNLOAD_OFF = 1,
    DAVRODS_FORCE_DOWNLOAD_ON,
  } force_download;

} davrods_dir_conf_t;

extern const davrods_dir_conf_t default_config;

// Access configuration. Fall back to default config if a value is 0/NULL.
#define DAVRODS_CONF(x, y) ((x)->y ? (x)->y : default_config.y)

extern const command_rec davrods_directives[];

void *davrods_create_dir_config(apr_pool_t *p, char *dir);
void *davrods_merge_dir_config(apr_pool_t *p, void *base, void *overrides);

#endif /* _DAVRODS_CONFIG_H_ */
